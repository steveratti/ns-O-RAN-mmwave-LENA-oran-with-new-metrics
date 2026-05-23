/*
 * xapp_handover.c  —  O-RAN A3-event handover decision xApp
 *
 * Applies 3GPP A3-event logic:
 *   Trigger when: RSRP_best_neighbor > RSRP_serving + HYST_DB
 *   for TTT_PERIODS consecutive KPM report periods.
 *
 * Outputs:
 *   Terminal : per-UE A3 status + handover events
 *   CSV      : handover_events.csv
 *   CSV      : ho_rsrp_state.csv
 */

/* ── FlexRIC headers (mirror xapp_kpm_moni.c exactly) ── */
#include "../../../../src/xApp/e42_xapp_api.h"
#include "../../../../src/util/time_now_us.h"
#include "../../../../src/util/alg_ds/ds/lock_guard/lock_guard.h"
#include "../../../../src/util/e.h"

/* ── Standard C ── */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pthread.h>
#include <unistd.h>

#define KPM_ran_function_id 2


/* ── Tunable A3 parameters ── */
#define HYST_DB       3.0   /* hysteresis threshold (dB)            */
#define TTT_PERIODS   2     /* time-to-trigger: consecutive reports  */
#define PERIOD_MS     100   /* KPM granularity (ms)                  */
#define MAX_UE        64

/* ── Log files ── */
static FILE *ho_events_f  = NULL;
static FILE *ho_state_f   = NULL;

/* ── Per-UE A3 tracking ── */
typedef struct {
    int    ue_id;
    int    serving_cell;
    double serving_rsrp;
    int    best_cell;
    double best_rsrp;
    int    a3_count;       /* consecutive periods above threshold */
    int    valid;
} ue_ho_t;

static ue_ho_t        g_ue[MAX_UE];
static int            g_ue_n = 0;
static pthread_mutex_t g_mtx = PTHREAD_MUTEX_INITIALIZER;

static ue_ho_t* get_ue(int uid) {
    for (int i = 0; i < g_ue_n; i++)
        if (g_ue[i].ue_id == uid) return &g_ue[i];
    if (g_ue_n >= MAX_UE) return NULL;
    ue_ho_t* s    = &g_ue[g_ue_n++];
    s->ue_id      = uid;
    s->serving_cell = -1;
    s->serving_rsrp = -999.0;
    s->best_cell  = -1;
    s->best_rsrp  = -999.0;
    s->a3_count   = 0;
    s->valid      = 1;
    return s;
}

static void fire_ho(long long ts_ms, ue_ho_t* s) {
    double delta = s->best_rsrp - s->serving_rsrp;
    printf("\n  ╔══ HANDOVER EVENT ══════════════════════════════════╗\n");
    printf("  ║  UE %-6d  Serving Cell %-2d  RSRP=%.1f dBm          ║\n",
           s->ue_id, s->serving_cell, s->serving_rsrp);
    printf("  ║  → Target  Cell %-2d  RSRP=%.1f dBm  (Δ=+%.1f dB)    ║\n",
           s->best_cell, s->best_rsrp, delta);
    printf("  ╚════════════════════════════════════════════════════╝\n\n");
    if (ho_events_f)
        fprintf(ho_events_f, "%lld,%d,%d,%.2f,%d,%.2f,%.2f\n",
                ts_ms, s->ue_id, s->serving_cell, s->serving_rsrp,
                s->best_cell, s->best_rsrp, delta);
    s->a3_count = 0;
}

/* ── Metric name helper ── */
static void copy_meas_name(char* dst, size_t dstsz, byte_array_t const* ba) {
    size_t n = ba->len < dstsz - 1 ? ba->len : dstsz - 1;
    memcpy(dst, ba->buf, n);
    dst[n] = '\0';
}

/* ── Process one FORMAT-1 block for a given UE ── */
static void process_f1(long long ts_ms,
                        int raw_uid,
                        kpm_ind_msg_format_1_t const* f1)
{
    char name[128];
    double srv_rsrp  = -999.0;
    int    srv_cell  = -1;
    double best_rsrp = -999.0;
    int    best_cell = -1;

    size_t max_i = f1->meas_info_lst_len;
    if (f1->meas_data_lst_len == 0) return;
    size_t max_rec = f1->meas_data_lst[0].meas_record_len;
    if (max_i > max_rec) max_i = max_rec;

    for (size_t i = 0; i < max_i; i++) {
        meas_type_t const mt = f1->meas_info_lst[i].meas_type;
        if (mt.type != NAME_MEAS_TYPE) continue;
        meas_record_lst_t const rec = f1->meas_data_lst[0].meas_record_lst[i];
        double val = rec.real_val;  /* RSRP/RSRQ are always real values */

        copy_meas_name(name, sizeof(name), &mt.name);

        /* Serving RSRP */
        if ((strstr(name,"L3.RSRP") || strstr(name,"NR.RSRP.UEID"))
             && !strstr(name,"_cell_"))
            srv_rsrp = val;

        /* Serving cell from NR.ServCell.UEID_cell_N */
        if (strstr(name,"ServCell") && strstr(name,"_cell_")) {
            char *p = strstr(name,"_cell_");
            int cid = -1;
            if (p) sscanf(p, "_cell_%d", &cid);
            if (cid > 0) srv_cell = cid;
        }

        /* LTE serving: L3servingRSRP_cell_C_UEID_U */
        if (strstr(name,"servingRSRP") || strstr(name,"ServingRSRP")) {
            int cid = -1, uid2 = -1;
            if (sscanf(name, "L3servingRSRP_cell_%d_UEID_%d", &cid, &uid2) == 2 ||
                sscanf(name, "L3ServingRSRP_cell_%d_UEID_%d", &cid, &uid2) == 2) {
                ue_ho_t* s = get_ue(uid2);
                if (s) { s->serving_rsrp = val; if (cid > 0) s->serving_cell = cid; }
            }
        }

        /* Neighbour RSRP list: L3neighRSRPListOf_UEID_U_of_Cell_C */
        if (strstr(name,"neighRSRPListOf_UEID_")) {
            int uid2 = -1, srv_cid = -1;
            if (sscanf(name,"L3neighRSRPListOf_UEID_%d_of_Cell_%d",&uid2,&srv_cid)==2) {
                ue_ho_t* s = get_ue(uid2);
                if (s && val > s->best_rsrp) {
                    s->best_rsrp  = val;
                    /* neighbor cell ID arrives as paired integer value — track max only */
                }
                if (s && srv_cid > 0 && s->serving_cell < 0) s->serving_cell = srv_cid;
            }
        }
    }

    /* Update mmWave UE state */
    if (raw_uid > 0) {
        ue_ho_t* s = get_ue(raw_uid);
        if (s) {
            if (srv_rsrp  > -998.0) s->serving_rsrp  = srv_rsrp;
            if (srv_cell  > 0)      s->serving_cell   = srv_cell;
            if (best_rsrp > s->best_rsrp) { s->best_rsrp = best_rsrp; s->best_cell = best_cell; }
        }
    }

    /* ── A3 evaluation over all known UEs ── */
    for (int i = 0; i < g_ue_n; i++) {
        ue_ho_t* s = &g_ue[i];
        if (!s->valid || s->serving_rsrp <= -998.0 || s->best_rsrp <= -998.0) continue;
        double delta = s->best_rsrp - s->serving_rsrp;
        if (delta > HYST_DB) {
            s->a3_count++;
            printf("  [A3 UE=%-6d] Srv Cell %d RSRP=%.1f | Best neigh RSRP=%.1f | Δ=%.1fdB | TTT %d/%d\n",
                   s->ue_id, s->serving_cell, s->serving_rsrp,
                   s->best_rsrp, delta, s->a3_count, TTT_PERIODS);
            if (s->a3_count >= TTT_PERIODS) fire_ho(ts_ms, s);
        } else {
            if (s->a3_count > 0)
                printf("  [A3 UE=%-6d] Condition cleared (Δ=%.1fdB < %.1fdB)\n",
                       s->ue_id, delta, HYST_DB);
            s->a3_count = 0;
        }
        if (ho_state_f)
            fprintf(ho_state_f, "%lld,%d,%d,%.2f,%d,%.2f,%d\n",
                    ts_ms, s->ue_id, s->serving_cell, s->serving_rsrp,
                    s->best_cell, s->best_rsrp, s->a3_count);
    }
}

/* ── KPM callback ── */
static void sm_cb_kpm(sm_ag_if_rd_t const* rd) {
    assert(rd && rd->type == INDICATION_MSG_AGENT_IF_ANS_V0);
    assert(rd->ind.type == KPM_STATS_V3_0);
    lock_guard(&g_mtx);

    kpm_ind_msg_t const* msg = &rd->ind.kpm.ind.msg;
    long long ts_ms = (long long)(
        rd->ind.kpm.ind.hdr.kpm_ric_ind_hdr_format_1.collectStartTime / 1000);

    if (msg->type == FORMAT_3_INDICATION_MESSAGE) {
        kpm_ind_msg_format_3_t const* frm3 = &msg->frm_3;
        for (size_t u = 0; u < frm3->ue_meas_report_lst_len; u++) {
            ue_id_e2sm_t const ue_id_e2sm = frm3->meas_report_per_ue[u].ue_meas_report_lst;
            (void)ue_id_e2sm;  /* UE ID available if needed */
            int uid = (int)(u + 1);  /* use report index as UE ID */
            process_f1(ts_ms, uid, &frm3->meas_report_per_ue[u].ind_msg_format_1);
        }
    } else if (msg->type == FORMAT_1_INDICATION_MESSAGE) {
        process_f1(ts_ms, -1, &msg->frm_1);
    }

    if (ho_events_f)  fflush(ho_events_f);
    if (ho_state_f)   fflush(ho_state_f);
}

/* ── KPM subscription (mirrors xapp_kpm_moni pattern) ── */
static label_info_lst_t fill_kpm_label(void) {
    label_info_lst_t l = {0};
    l.noLabel = ecalloc(1, sizeof(enum_value_e));
    *l.noLabel = TRUE_ENUM_VALUE;
    return l;
}

static kpm_sub_data_t make_kpm_sub(void) {
    kpm_sub_data_t s = {0};
    s.ev_trg_def.type = FORMAT_1_RIC_EVENT_TRIGGER;
    s.ev_trg_def.kpm_ric_event_trigger_format_1.report_period_ms = PERIOD_MS;
    s.sz_ad = 1;
    s.ad = calloc(1, sizeof(kpm_act_def_t));
    assert(s.ad);
    s.ad->type = FORMAT_1_ACTION_DEFINITION;
    s.ad->frm_1.gran_period_ms = PERIOD_MS;

    /* FlexRIC encoder requires meas_info_lst_len >= 1 */
    static const char* const kMetrics[] = {
        "NR.RSRP.UEID", "NR.RSRQ.UEID",
        "L3servingRSRP", "L3servingRSRQ",
        "L3servingRSSI"
    };
    size_t const nMetrics = sizeof(kMetrics) / sizeof(kMetrics[0]);
    s.ad->frm_1.meas_info_lst_len = nMetrics;
    s.ad->frm_1.meas_info_lst = calloc(nMetrics, sizeof(meas_info_format_1_lst_t));
    assert(s.ad->frm_1.meas_info_lst);
    for (size_t i = 0; i < nMetrics; i++) {
        meas_info_format_1_lst_t* m = &s.ad->frm_1.meas_info_lst[i];
        m->meas_type.type = NAME_MEAS_TYPE;
        m->meas_type.name.buf = (uint8_t*)strdup(kMetrics[i]);
        m->meas_type.name.len = strlen(kMetrics[i]);
        m->label_info_lst_len = 1;
        m->label_info_lst = ecalloc(1, sizeof(label_info_lst_t));
        m->label_info_lst[0] = fill_kpm_label();
    }
    return s;
}

/* ── Main ── */
int main(int argc, char* argv[]) {
    /* Open CSV files */
    ho_events_f = fopen("handover_events.csv", "a");
    if (ho_events_f) {
        fseek(ho_events_f, 0, SEEK_END);
        if (ftell(ho_events_f) == 0)
            fprintf(ho_events_f,
                "timestamp_ms,ue_id,serving_cell_id,serving_rsrp_dBm,"
                "target_cell_id,target_rsrp_dBm,delta_dB\n");
    }
    ho_state_f = fopen("ho_rsrp_state.csv", "a");
    if (ho_state_f) {
        fseek(ho_state_f, 0, SEEK_END);
        if (ftell(ho_state_f) == 0)
            fprintf(ho_state_f,
                "timestamp_ms,ue_id,serving_cell_id,serving_rsrp_dBm,"
                "best_neighbor_cell_id,best_neighbor_rsrp_dBm,a3_counter\n");
    }

    memset(g_ue, 0, sizeof(g_ue));

    fr_args_t args = init_fr_args(argc, argv);
    init_xapp_api(&args);
    sleep(1);

    e2_node_arr_xapp_t nodes = e2_nodes_xapp_api();
    defer({ free_e2_node_arr_xapp(&nodes); });
    assert(nodes.len > 0 && "No E2 nodes found");

    printf("╔══ Handover xApp ════════════════════════════════════╗\n");
    printf("║  Hysteresis=%-.1fdB  TTT=%dx%dms  Nodes=%u            ║\n",
           HYST_DB, TTT_PERIODS, PERIOD_MS, (unsigned)nodes.len);
    printf("╚═════════════════════════════════════════════════════╝\n\n");

    sm_ans_xapp_t* hdl = calloc(nodes.len, sizeof(sm_ans_xapp_t));
    assert(hdl);
    for (size_t i = 0; i < nodes.len; i++) {
        kpm_sub_data_t sub = make_kpm_sub();
        hdl[i] = report_sm_xapp_api(&nodes.n[i].id, KPM_ran_function_id, &sub, sm_cb_kpm);
        if (!hdl[i].success) printf("  WARNING: subscription failed for node %zu\n", i);
        else                  printf("  Subscribed to node %zu\n", i);
        free_kpm_sub_data(&sub);
    }

    while (1) { sleep(60); }

    for (size_t i = 0; i < nodes.len; i++)
        if (hdl[i].success) rm_report_sm_xapp_api(hdl[i].u.handle);
    free(hdl);
    if (ho_events_f) fclose(ho_events_f);
    if (ho_state_f)  fclose(ho_state_f);
    return 0;
}
