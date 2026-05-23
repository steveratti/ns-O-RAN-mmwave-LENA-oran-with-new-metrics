/******************************************************************************
 * Infinite Running KPM xApp with EXTENDED Parameter Logging & RAW DISCOVERY
 * * FEATURES:
 * 1. InfluxDB Writing
 * 2. Dedicated L3 SINR Text Log File (l3_sinr_log.csv)
 * 3. Dedicated THROUGHPUT Log -> Includes BitRate UL/DL & Volume UL/DL
 * 4. Dedicated LATENCY Log -> Includes Delay UL/DL
 * 5. Smart Mapping: Auto-learns link between Raw IDs and Friendly IDs
 * 6. RAW DISCOVERY: Pre-Scans block to perfectly label starting metrics
 * 7. Metric Appending: Har metric ke end mein UE ID lagata hai display ke liye
 * 8. RSRP Log: Dedicated RSRP logging to rsrp_log.csv
 ******************************************************************************/

// Core FlexRIC includes
#include "../../../../src/xApp/e42_xapp_api.h"
#include "../../../../src/sm/rc_sm/ie/ir/ran_param_struct.h"
#include "../../../../src/sm/rc_sm/ie/ir/ran_param_list.h"
#include "../../../../src/util/time_now_us.h"
#include "../../../../src/util/alg_ds/ds/lock_guard/lock_guard.h"
#include "../../../../src/sm/rc_sm/rc_sm_id.h"
#include "../../../../src/util/e.h"

// Standard C includes
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include <ctype.h>
#include <stdint.h> 

// Include curl for InfluxDB
#include <curl/curl.h>

/* Global settings */
#define PERIOD_MS 100
static pthread_mutex_t g_mtx;

// --- LOG FILES ---
static FILE *all_kpis_log_file = NULL;
#define ALL_KPIS_LOG_FILENAME "all_kpis.csv"

static FILE *rsrp_log_file = NULL;
#define RSRP_LOG_FILENAME "rsrp_log.csv"
static FILE *rsrq_log_file = NULL;
#define RSRQ_LOG_FILENAME "rsrq_log.csv"
static FILE *neighbor_cmp_log_file = NULL;
#define NEIGHBOR_CMP_LOG_FILENAME "neighbor_comparison_log.csv"
#define RSRP_TRACK_MAX 64
static double g_serving_rsrp_tracked[RSRP_TRACK_MAX];
static int    g_serving_rsrp_valid[RSRP_TRACK_MAX];

static FILE *rssi_log_file = NULL;
#define RSSI_LOG_FILENAME "rssi_log.csv"

static FILE *throughput_log_file = NULL;
#define THROUGHPUT_LOG_FILENAME "throughput_log.csv"

static FILE *latency_log_file = NULL;
#define LATENCY_LOG_FILENAME "latency_log.csv"

#define INFLUXDB_URL "http://localhost:8086/write?db=influx"

// --- Buffering Settings ---
#define INITIAL_BUFFER_CAPACITY 15
#define MAX_NEIGHBOR_BUFFERS 128 

// --- SMART ID MAPPING SYSTEM ---
#define MAX_TRACKED_UES 256
typedef struct {
    int64_t raw_id;      
    int friendly_id;     
    int serving_cell_id;
} id_map_t;

static id_map_t g_id_map[MAX_TRACKED_UES];
static int g_id_map_count = 0;

static void update_id_map(int64_t raw_id, int friendly_id) {
    if (raw_id == 0 || friendly_id <= 0) return;

    for (int i = 0; i < g_id_map_count; i++) {
        if (g_id_map[i].raw_id == raw_id) {
            if (g_id_map[i].friendly_id != friendly_id) {
                g_id_map[i].friendly_id = friendly_id;
            }
            return;
        }
    }

    if (g_id_map_count < MAX_TRACKED_UES) {
        g_id_map[g_id_map_count].raw_id = raw_id;
        g_id_map[g_id_map_count].friendly_id = friendly_id;
        g_id_map[g_id_map_count].serving_cell_id = -1;
        g_id_map_count++;
    }
}

static void update_serving_cell_id(int64_t raw_id, int friendly_id, int serving_cell_id) {
    if (raw_id == 0 || friendly_id <= 0) return;
    for (int i = 0; i < g_id_map_count; i++) {
        if (g_id_map[i].raw_id == raw_id) {
            g_id_map[i].serving_cell_id = serving_cell_id;
            return;
        }
    }
    if (g_id_map_count < MAX_TRACKED_UES) {
        g_id_map[g_id_map_count].raw_id = raw_id;
        g_id_map[g_id_map_count].friendly_id = friendly_id;
        g_id_map[g_id_map_count].serving_cell_id = serving_cell_id;
        g_id_map_count++;
    }
}

static int get_serving_cell_id(int64_t raw_id, int friendly_id) {
    for (int i = 0; i < g_id_map_count; i++) {
        if ((raw_id != 0 && g_id_map[i].raw_id == raw_id) || (friendly_id > 0 && g_id_map[i].friendly_id == friendly_id)) {
            if (g_id_map[i].serving_cell_id > 0) return g_id_map[i].serving_cell_id;
        }
    }
    return -1;
}

static int64_t get_mapped_id(int64_t raw_id) {
    for (int i = 0; i < g_id_map_count; i++) {
        if (g_id_map[i].raw_id == raw_id) {
            return (int64_t)g_id_map[i].friendly_id;
        }
    }
    return raw_id; 
}

typedef struct {
    uint64_t key;
    int ue_id;
    int serving_cell_id;
    int metric_type;
    double* values;
    size_t val_count;
    size_t val_capacity;
    int* neighbor_ids;
    size_t id_count;
    size_t id_capacity;
} neighbor_report_buffer_t;

// --- Helper Functions ---
static uint64_t create_neighbor_buffer_key(int ue_id, int serving_cell_id, int metric_type) { return ((uint64_t)metric_type << 32) | ((uint64_t)serving_cell_id << 16) | (uint64_t)ue_id; }
static void init_neighbor_buffer(neighbor_report_buffer_t* buffer, uint64_t key, int ue_id, int serving_cell_id, int metric_type) {
    buffer->key = key; buffer->ue_id = ue_id; buffer->serving_cell_id = serving_cell_id; buffer->metric_type = metric_type;
    buffer->values = malloc(INITIAL_BUFFER_CAPACITY * sizeof(double)); buffer->val_count = 0; buffer->val_capacity = INITIAL_BUFFER_CAPACITY;
    buffer->neighbor_ids = malloc(INITIAL_BUFFER_CAPACITY * sizeof(int)); buffer->id_count = 0; buffer->id_capacity = INITIAL_BUFFER_CAPACITY;
    assert(buffer->values && buffer->neighbor_ids);
}
static void free_neighbor_buffer_data(neighbor_report_buffer_t* buffer) { free(buffer->values); free(buffer->neighbor_ids); buffer->values = NULL; buffer->neighbor_ids = NULL; }
static neighbor_report_buffer_t* find_or_create_buffer(neighbor_report_buffer_t* buffers, size_t* buffer_count, uint64_t key, int ue_id, int serving_cell_id, int metric_type) {
    for (size_t i = 0; i < *buffer_count; ++i) { if (buffers[i].key == key) return &buffers[i]; }
    if (*buffer_count >= MAX_NEIGHBOR_BUFFERS) return NULL;
    init_neighbor_buffer(&buffers[*buffer_count], key, ue_id, serving_cell_id, metric_type); return &buffers[(*buffer_count)++];
}
static void add_val_to_buffer(neighbor_report_buffer_t* buffer, double value) {
    if (buffer->val_count >= buffer->val_capacity) { buffer->val_capacity *= 2; buffer->values = realloc(buffer->values, buffer->val_capacity * sizeof(double)); assert(buffer->values); }
    buffer->values[buffer->val_count++] = value;
}
static void add_id_to_buffer(neighbor_report_buffer_t* buffer, int neighbor_id) {
    if (buffer->id_count >= buffer->id_capacity) { buffer->id_capacity *= 2; buffer->neighbor_ids = realloc(buffer->neighbor_ids, buffer->id_capacity * sizeof(int)); assert(buffer->neighbor_ids); }
    buffer->neighbor_ids[buffer->id_count++] = neighbor_id;
}
static int parse_cell_id_from_param(const char* param_name) {
    const char* cell_marker = strstr(param_name, "_cell_"); if (!cell_marker) cell_marker = strstr(param_name, "_Cell_"); 
    if (cell_marker) {
        char* end_ptr; const char* num_start = cell_marker + strlen("_cell_"); long cell_id = strtol(num_start, &end_ptr, 10);
        if (end_ptr != num_start && (*end_ptr == '\0' || *end_ptr == '.' || *end_ptr == '_')) return (int)cell_id;
    } return -1;
}

// BULLETPROOF STRING EXTRACTION 
static int extract_id_from_string(const char* param) {
    char* ueid_ptr = strstr((char*)param, "_UEID_");
    if (ueid_ptr) {
        char* num_start = ueid_ptr + 6; 
        while (*num_start && !isdigit(*num_start)) num_start++;
        if (isdigit(*num_start)) return atoi(num_start);
    } 
    return -1;
}

static void write_metric_to_influxdb_generic(const char* measurement_prefix, int64_t ue_id_context, const char* ue_id_f1ap_tag_str, const char* original_metric_name, double metric_value, long long base_timestamp_us) {
    CURL *curl; char data_buffer[2048]; char full_measurement_name[256]; char field_key[256]; long current_timestamp_ns = (long)base_timestamp_us * 1000; char tags_buffer[512] = ""; int tag_count = 0;
    snprintf(full_measurement_name, sizeof(full_measurement_name), "%s_general", measurement_prefix);
    strncpy(field_key, original_metric_name, sizeof(field_key) -1); field_key[sizeof(field_key)-1] = '\0';
    for(int i = 0; field_key[i]; i++){ if(field_key[i] == '.' || field_key[i] == '-' || field_key[i] == '(' || field_key[i] == ')') field_key[i] = '_'; }
    size_t len = strlen(field_key); while(len > 0 && field_key[len-1] == '_') { field_key[len-1] = '\0'; len--; }

    if (strstr(original_metric_name, ".UEID") != NULL && ue_id_f1ap_tag_str && strlen(ue_id_f1ap_tag_str) > 0) { snprintf(tags_buffer, sizeof(tags_buffer), "ue_id=%s", ue_id_f1ap_tag_str); tag_count++; } 
    int64_t mapped_id = get_mapped_id(ue_id_context); if (tag_count == 0 && mapped_id > 0) { snprintf(tags_buffer, sizeof(tags_buffer), "ue_id_int=%ld", (long)mapped_id); tag_count++; }
    int parsed_cell_id = parse_cell_id_from_param(original_metric_name);
    if (parsed_cell_id != -1) { if (tag_count > 0) strncat(tags_buffer, ",", sizeof(tags_buffer) - strlen(tags_buffer) - 1); char cell_tag[64]; snprintf(cell_tag, sizeof(cell_tag), "cell_id=%d", parsed_cell_id); strncat(tags_buffer, cell_tag, sizeof(tags_buffer) - strlen(tags_buffer) - 1); tag_count++; }
    if (tag_count > 0) snprintf(data_buffer, sizeof(data_buffer), "%s,%s %s=%.6f %ld", full_measurement_name, tags_buffer, field_key, metric_value, current_timestamp_ns);
    else snprintf(data_buffer, sizeof(data_buffer), "%s %s=%.6f %ld", full_measurement_name, field_key, metric_value, current_timestamp_ns);

    curl = curl_easy_init();
    if(curl) { curl_easy_setopt(curl, CURLOPT_URL, INFLUXDB_URL); curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data_buffer); curl_easy_perform(curl); curl_easy_cleanup(curl); }
}

static void write_l3_sinr_data_to_influxdb(long long timestamp_ms, const char* ue_id_f1ap_tag, int parsed_ue_id, int serving_cell_id, int neighbor_cell_id, const char* metric_type, double sinr_value, int64_t ue_id_context) {
    (void)neighbor_cell_id;
    if (ue_id_context == 0 && parsed_ue_id == -1) return; 
    CURL *curl; char data_buffer[2048]; long long timestamp_ns = timestamp_ms * 1000000; const char* measurement_name = "l3_kpm_sinr_reports"; char tags_str[512];
    snprintf(tags_str, sizeof(tags_str), "gnb_id=%ld,ue_id_f1ap=%s,parsed_ue_id=%d,serving_cell_id=%d,metric_type=%s", (long)ue_id_context, (ue_id_f1ap_tag && strlen(ue_id_f1ap_tag) > 0) ? ue_id_f1ap_tag : "unknown", parsed_ue_id, serving_cell_id, metric_type);
    snprintf(data_buffer, sizeof(data_buffer), "%s,%s sinr_db=%.2f %lld", measurement_name, tags_str, sinr_value, timestamp_ns);
    curl = curl_easy_init();
    if(curl) { curl_easy_setopt(curl, CURLOPT_URL, INFLUXDB_URL); curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data_buffer); curl_easy_perform(curl); curl_easy_cleanup(curl); }
}

static char ue_id_buffer[128];

static int64_t log_du_ue_id(ue_id_e2sm_t ue_id) {
    printf("UE ID type = gNB-DU, gnb_cu_ue_f1ap = %u\n", ue_id.gnb_du.gnb_cu_ue_f1ap);
    snprintf(ue_id_buffer, sizeof(ue_id_buffer), "gnb_cu_ue_f1ap_%u", ue_id.gnb_du.gnb_cu_ue_f1ap);
    int64_t id = ue_id.gnb_du.gnb_cu_ue_f1ap;
    if (id == 0 && ue_id.gnb_du.ran_ue_id) id = *ue_id.gnb_du.ran_ue_id;
    return id;
}

static int64_t log_cuup_ue_id(ue_id_e2sm_t ue_id) {
    printf("UE ID type = gNB-CU-UP, gnb_cu_cp_ue_e1ap = %u\n", ue_id.gnb_cu_up.gnb_cu_cp_ue_e1ap);
    snprintf(ue_id_buffer, sizeof(ue_id_buffer), "gnb_cu_cp_ue_e1ap_%u", ue_id.gnb_cu_up.gnb_cu_cp_ue_e1ap);
    int64_t id = ue_id.gnb_cu_up.gnb_cu_cp_ue_e1ap;
    if (id == 0 && ue_id.gnb_cu_up.ran_ue_id) id = *ue_id.gnb_cu_up.ran_ue_id;
    return id;
}

typedef int64_t (*ue_id_logger_func)(ue_id_e2sm_t);
static ue_id_logger_func g_ue_id_loggers[END_UE_ID_E2SM] = {
    log_du_ue_id, log_cuup_ue_id, NULL, NULL, NULL, NULL
};

// --- Measurement Logging ---
static void log_int_value(byte_array_t name, meas_record_lst_t meas_record, int64_t ue_id_ctx, const char* current_ue_id_f1ap_tag, long long base_timestamp_us, neighbor_report_buffer_t* buffers, size_t* buffer_count) {
    char *param = (char*)name.buf;
    if (strstr(param, "_Fake") != NULL) return; // Skip placeholder metrics
    if ((strstr(param, "L3neighSINRListOf_UEID_") != NULL || strstr(param, "L3neighRSRPListOf_UEID_") != NULL) && strstr(param, "_of_Cell_") != NULL) {
        int ue_id_in_metric = -1; int serving_cell_id = -1;
        int m_type = (strstr(param, "SINR") != NULL) ? 1 : 2;
        if (sscanf(param, "L3neighSINRListOf_UEID_%d_of_Cell_%d", &ue_id_in_metric, &serving_cell_id) == 2 ||
            sscanf(param, "L3neighRSRPListOf_UEID_%d_of_Cell_%d", &ue_id_in_metric, &serving_cell_id) == 2) {
            uint64_t key = create_neighbor_buffer_key(ue_id_in_metric, serving_cell_id, m_type);
            neighbor_report_buffer_t* buffer = find_or_create_buffer(buffers, buffer_count, key, ue_id_in_metric, serving_cell_id, m_type);
            if (buffer) add_id_to_buffer(buffer, meas_record.int_val);
            update_id_map(ue_id_ctx, ue_id_in_metric);
            update_serving_cell_id(ue_id_ctx, ue_id_in_metric, serving_cell_id);
            /* Track serving RSRP for neighbor comparison */
            if (strstr(param, "RSRP") != NULL &&
                ue_id_in_metric > 0 && ue_id_in_metric < RSRP_TRACK_MAX) {
                g_serving_rsrp_tracked[ue_id_in_metric] = meas_record.real_val;
                g_serving_rsrp_valid[ue_id_in_metric]   = 1;
            }
        }
        return;
    }

    int64_t friendly_ue_id = get_mapped_id(ue_id_ctx);
    long long timestamp_ms = base_timestamp_us / 1000;
    int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
    if (all_kpis_log_file) {
        fprintf(all_kpis_log_file, "%lld,%ld,%d,-1,%s,%lld,-\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, param, (long long)meas_record.int_val);
    }
    write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, (double)meas_record.int_val, base_timestamp_us);
}

static void log_real_value(byte_array_t name, meas_record_lst_t meas_record, int64_t ue_id_ctx, const char* current_ue_id_f1ap_tag, long long base_timestamp_us, neighbor_report_buffer_t* buffers, size_t* buffer_count) {
    char *param = (char*)name.buf; long long timestamp_ms = base_timestamp_us / 1000; int64_t friendly_ue_id = 0;
    if (strstr(param, "_Fake") != NULL) return; // Skip placeholder metrics

    int extracted_id = extract_id_from_string(param);
    if (extracted_id > 0) { friendly_ue_id = (int64_t)extracted_id; update_id_map(ue_id_ctx, (int)friendly_ue_id); }
    if (friendly_ue_id == 0) friendly_ue_id = get_mapped_id(ue_id_ctx); 
    if (strstr(param, "cellAverageLatency") != NULL || strstr(param, "_cell_") != NULL) { if (friendly_ue_id == ue_id_ctx) friendly_ue_id = -1; }
    if (strstr(param, "L3neighSINRListOf_UEID_") != NULL || strstr(param, "L3neighRSRPListOf_UEID_") != NULL) {
        int ue_id_in_metric = -1; int serving_cell_id = -1;
        int m_type = (strstr(param, "SINR") != NULL) ? 1 : 2;
        if (sscanf(param, "L3neighSINRListOf_UEID_%d_of_Cell_%d", &ue_id_in_metric, &serving_cell_id) == 2 ||
            sscanf(param, "L3neighRSRPListOf_UEID_%d_of_Cell_%d", &ue_id_in_metric, &serving_cell_id) == 2) {
            uint64_t key = create_neighbor_buffer_key(ue_id_in_metric, serving_cell_id, m_type);
            neighbor_report_buffer_t* buffer = find_or_create_buffer(buffers, buffer_count, key, ue_id_in_metric, serving_cell_id, m_type);
            if (buffer) add_val_to_buffer(buffer, meas_record.real_val);
            update_id_map(ue_id_ctx, ue_id_in_metric); 
            update_serving_cell_id(ue_id_ctx, ue_id_in_metric, serving_cell_id);
            /* Track serving RSRP for neighbor comparison */
            if (strstr(param, "RSRP") != NULL &&
                ue_id_in_metric > 0 && ue_id_in_metric < RSRP_TRACK_MAX) {
                g_serving_rsrp_tracked[ue_id_in_metric] = meas_record.real_val;
                g_serving_rsrp_valid[ue_id_in_metric]   = 1;
            }
        } return;
    }

    if (strstr(param, "L3servingSINR3gpp") != NULL || strstr(param, "L3servingRSRP") != NULL ||
        strstr(param, "L3servingRSSI") != NULL || strstr(param, "L3servingRSRQ") != NULL) {
        int ue_id_in_metric = -1; int serving_cell_id = -1;
        const char* metric_type_str = NULL;

        if (sscanf(param, "L3servingSINR3gpp_cell_%d_UEID_%d", &serving_cell_id, &ue_id_in_metric) == 2) {
            metric_type_str = "L3ServingSINR";
        } else if (sscanf(param, "L3servingRSRP_cell_%d_UEID_%d", &serving_cell_id, &ue_id_in_metric) == 2) {
            metric_type_str = "L3ServingRSRP";
        } else if (sscanf(param, "L3servingRSSI_cell_%d_UEID_%d", &serving_cell_id, &ue_id_in_metric) == 2) {
            metric_type_str = "L3ServingRSSI";
        } else if (sscanf(param, "L3servingRSRQ_cell_%d_UEID_%d", &serving_cell_id, &ue_id_in_metric) == 2) {
            metric_type_str = "L3ServingRSRQ";
        } else if (sscanf(param, "L3servingRSRQ_cell_%d_UEID_%d", &serving_cell_id, &ue_id_in_metric) == 2) {
            metric_type_str = "L3ServingRSRQ";
        }

        if (metric_type_str) {
            update_id_map(ue_id_ctx, ue_id_in_metric);
            update_serving_cell_id(ue_id_ctx, ue_id_in_metric, serving_cell_id);
            /* Track serving RSRP for neighbor comparison */
            if (strstr(param, "RSRP") != NULL &&
                ue_id_in_metric > 0 && ue_id_in_metric < RSRP_TRACK_MAX) {
                g_serving_rsrp_tracked[ue_id_in_metric] = meas_record.real_val;
                g_serving_rsrp_valid[ue_id_in_metric]   = 1;
            }
            if (all_kpis_log_file) {
                fprintf(all_kpis_log_file, "%lld,%d,%d,-1,%s,%.2f,%s\n", timestamp_ms, ue_id_in_metric, serving_cell_id, metric_type_str, meas_record.real_val,
                    (strstr(metric_type_str,"RSRQ") != NULL ? "dB" : (strstr(metric_type_str,"RSRP") != NULL || strstr(metric_type_str,"RSSI") != NULL) ? "dBm" : "-"));
            }
            write_l3_sinr_data_to_influxdb(timestamp_ms, current_ue_id_f1ap_tag, ue_id_in_metric, serving_cell_id, -1, metric_type_str, meas_record.real_val, ue_id_ctx);
            
            /* Write RSRQ to dedicated rsrq log */
            if (rsrq_log_file && strstr(metric_type_str, "RSRQ") != NULL) {
                fprintf(rsrq_log_file, "%lld,%d,%d,-1,%s,%.2f,dB\n",
                        timestamp_ms, ue_id_in_metric, serving_cell_id, metric_type_str, meas_record.real_val);
            }
            /* Write RSSI to dedicated rssi log */
            if (rssi_log_file && strstr(metric_type_str, "RSSI") != NULL) {
                fprintf(rssi_log_file, "%lld,%d,%d,-1,%s,%.2f,dBm\n",
                        timestamp_ms, ue_id_in_metric, serving_cell_id, metric_type_str, meas_record.real_val);
            }
            /* Write RSRP/RSRQ/RSSI to dedicated log with clear cell info */
            if (rsrp_log_file && (strcmp(metric_type_str,"L3ServingRSRP")==0 ||
                strcmp(metric_type_str,"L3ServingRSRQ")==0 || strcmp(metric_type_str,"L3ServingRSSI")==0)) {
                fprintf(rsrp_log_file, "%lld,%d,%d,serving,%s,%.2f,%s\n",
                        timestamp_ms, ue_id_in_metric, serving_cell_id, metric_type_str, meas_record.real_val,
                    (strstr(metric_type_str,"RSRQ") != NULL ? "dB" : (strstr(metric_type_str,"RSRP") != NULL || strstr(metric_type_str,"RSSI") != NULL) ? "dBm" : "-"));
            }
        }
    } else if (strstr(param, "CARR.AvgCQI.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (all_kpis_log_file) {
            fprintf(all_kpis_log_file, "%lld,%ld,%d,-1,AvgCQI,%.2f,-\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, "AvgCQI", meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "L1M.RSRP.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rsrp_log_file) {
            fprintf(rsrp_log_file, "%lld,%ld,%d,serving,LTE.RSRP,%.2f,dBm\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "L3.RSRP.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rsrp_log_file) {
            fprintf(rsrp_log_file, "%lld,%ld,%d,serving,L3.RSRP,%.2f,dBm\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "NR.RSRP.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rsrp_log_file) {
            fprintf(rsrp_log_file, "%lld,%ld,%d,serving,NR.RSRP,%.2f,dBm\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "NR.RSRQ.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rsrp_log_file) {
            fprintf(rsrp_log_file, "%lld,%ld,%d,serving,NR.RSRQ,%.2f,dB\n",
                    timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "NR.RSSI.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rsrp_log_file) {
            fprintf(rsrp_log_file, "%lld,%ld,%d,serving,NR.RSSI,%.2f,dBm\n",
                    timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "NR.RSRQ.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rsrp_log_file) {
            fprintf(rsrp_log_file, "%lld,%ld,%d,serving,NR.RSRQ,%.2f,dB\n",
                    timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "NR.RSSI.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rsrp_log_file) {
            fprintf(rsrp_log_file, "%lld,%ld,%d,serving,NR.RSSI,%.2f,dBm\n",
                    timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "L1M.RSSI.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rssi_log_file) {
            fprintf(rssi_log_file, "%lld,%ld,%d,-1,L1M.RSSI,%.2f,dBm\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else if (strstr(param, "Custom.RSSI.UEID") != NULL) {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (rssi_log_file) {
            fprintf(rssi_log_file, "%lld,%ld,%d,-1,Custom.RSSI,%.2f,dBm\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, meas_record.real_val);
        }
        write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
    } else {
        int serving_cell_id = get_serving_cell_id(ue_id_ctx, friendly_ue_id);
        if (all_kpis_log_file) {
            fprintf(all_kpis_log_file, "%lld,%ld,%d,-1,%s,%.6f,%s\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, param, meas_record.real_val,
                    (strstr(param,"RSRQ") != NULL ? "dB" : (strstr(param,"RSRP") != NULL || strstr(param,"RSSI") != NULL) ? "dBm" : "-"));
        }
        if (strstr(param, "Thp") != NULL || strstr(param, "BitRate") != NULL || strstr(param, "Volume") != NULL) {
            if (throughput_log_file) {
                fprintf(throughput_log_file, "%lld,%ld,%d,-1,%s,%.6f\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, param, meas_record.real_val);
            }
        }
        if (strstr(param, "Delay") != NULL) {
            if (latency_log_file) {
                fprintf(latency_log_file, "%lld,%ld,%d,-1,%s,%.6f\n", timestamp_ms, (long)friendly_ue_id, serving_cell_id, param, meas_record.real_val);
            }
        }
    }
    write_metric_to_influxdb_generic("kpm_ric", ue_id_ctx, current_ue_id_f1ap_tag, param, meas_record.real_val, base_timestamp_us);
}

typedef void (*meas_value_logger_func)(byte_array_t, meas_record_lst_t, int64_t, const char*, long long, neighbor_report_buffer_t*, size_t*);
static meas_value_logger_func g_meas_loggers[END_MEAS_VALUE] = { log_int_value, log_real_value, NULL };

static void match_meas_name_type(meas_type_t meas_type, meas_record_lst_t meas_record, int64_t ue_id_ctx, const char* ue_id_str, long long base_timestamp_us, neighbor_report_buffer_t* buffers, size_t* buffer_count) {
    meas_value_e val_type = meas_record.value;
    if (val_type < END_MEAS_VALUE && g_meas_loggers[val_type] != NULL) g_meas_loggers[val_type](meas_type.name, meas_record, ue_id_ctx, ue_id_str, base_timestamp_us, buffers, buffer_count);
}
static void match_id_meas_type(meas_type_t meas_type, meas_record_lst_t meas_record, int64_t ue_id_ctx, const char* ue_id_str, long long base_timestamp_us, neighbor_report_buffer_t* buffers, size_t* buffer_count) {
    (void)meas_type; (void)meas_record; (void)ue_id_ctx; (void)ue_id_str; (void)base_timestamp_us; (void)buffers; (void)buffer_count; printf("ID-based measurement encountered but not implemented.\n");
}
typedef void (*meas_type_checker_func)(meas_type_t, meas_record_lst_t, int64_t, const char*, long long, neighbor_report_buffer_t*, size_t*);
static meas_type_checker_func g_meas_type_checkers[END_MEAS_TYPE] = { match_meas_name_type, match_id_meas_type };

// Global state arrays for cross-report metric aggregation
static double g_brate_dl_kbps[MAX_TRACKED_UES] = {0};
static double g_brate_ul_kbps[MAX_TRACKED_UES] = {0};
static double g_retx_rate_dl[MAX_TRACKED_UES] = {0};
static double g_total_tx_dl[MAX_TRACKED_UES] = {0};      /* TB.TotNbrDl.1.UEID     */
static double g_total_init_tx_dl[MAX_TRACKED_UES] = {0}; /* TB.TotNbrDlInitial.UEID */
static double g_retx_rate_ul[MAX_TRACKED_UES] = {0};
static double g_spec_eff_dl[MAX_TRACKED_UES] = {0};
static double g_ul_dl_ratio[MAX_TRACKED_UES] = {0};
static double g_bler_composite[MAX_TRACKED_UES] = {0};
static double g_harq_err_rate_dl[MAX_TRACKED_UES] = {0};
static double g_rb_util_dl[MAX_TRACKED_UES] = {0};
static double g_rb_util_ul[MAX_TRACKED_UES] = {0};
static double g_mcs_asymmetry[MAX_TRACKED_UES] = {0};
static double g_rlc_loss_tx[MAX_TRACKED_UES] = {0};
static double g_rlc_hol_delay_ms[MAX_TRACKED_UES] = {0};
static double g_pdcp_reorder_rate[MAX_TRACKED_UES] = {0};
static double g_overhead_ratio[MAX_TRACKED_UES] = {0};

static void log_kpm_measurements(kpm_ind_msg_format_1_t const* msg_frm_1, int64_t ue_id_ctx, const char* ue_id_str, long long base_timestamp_us, neighbor_report_buffer_t* buffers, size_t* buffer_count) {
    printf("   -> Report contains %zu metrics.\n", msg_frm_1->meas_info_lst_len);
    
    { /* process all reports — info/data list lengths differ by design in KPM v2 */

        // ==========================================
        // PASS 1: THE PRE-SCANNER (Find the hidden ID first!)
        // ==========================================
        for (size_t i = 0; i < msg_frm_1->meas_info_lst_len; i++) {
             meas_type_t const mtype = msg_frm_1->meas_info_lst[i].meas_type;
             if (mtype.type == NAME_MEAS_TYPE) {
                 char metric_name[256];
                 snprintf(metric_name, sizeof(metric_name), "%s", (char*)mtype.name.buf);
                 int extracted = extract_id_from_string(metric_name);
                 if (extracted > 0) {
                     update_id_map(ue_id_ctx, extracted); // Learns the ID instantly
                 }
             }
        }

        // Fetch the mapped ID once for display
        int64_t display_ue_id = get_mapped_id(ue_id_ctx);

        // ==========================================
        // PASS 2: THE PRINTER (Append ID to metric names)
        // ==========================================
        bool has_net_kpis = false;
        int ue_idx = (display_ue_id > 0 && display_ue_id < MAX_TRACKED_UES) ? display_ue_id : 0;

        // Reset only per-report throughput; TB/PRB/BLER persist across report types
        if (ue_idx > 0) {
            g_brate_dl_kbps[ue_idx] = 0;
            g_brate_ul_kbps[ue_idx] = 0;
        }

        for (size_t i = 0; i < msg_frm_1->meas_info_lst_len; i++) {
             meas_type_t const mtype = msg_frm_1->meas_info_lst[i].meas_type;
             size_t data_idx = (i < msg_frm_1->meas_data_lst_len) ? i : (msg_frm_1->meas_data_lst_len - 1);
             meas_data_lst_t const d_item = msg_frm_1->meas_data_lst[data_idx];
             
             char raw_metric_name[256] = "UNKNOWN_METRIC";
             char display_name[300]; // Larger buffer for the appended name
             
             if (mtype.type == NAME_MEAS_TYPE) {
                 snprintf(raw_metric_name, sizeof(raw_metric_name), "%s", (char*)mtype.name.buf);
                 if (strstr(raw_metric_name, "_Fake") != NULL) continue; // Skip printing fake metrics
                 // If ID is valid and "_UEID_" is missing from the string, append it for visual clarity
                 if (strstr(raw_metric_name, "_UEID_") == NULL &&
                     strstr(raw_metric_name, ".UEID") == NULL && display_ue_id < 100000) {
                     snprintf(display_name, sizeof(display_name), "%s_UEID_%05ld", raw_metric_name, (long)display_ue_id);
                 } else {
                     snprintf(display_name, sizeof(display_name), "%s", raw_metric_name);
                 }
             } else if (mtype.type == ID_MEAS_TYPE) {
                 snprintf(raw_metric_name, sizeof(raw_metric_name), "ID_%d", mtype.id);
                 snprintf(display_name, sizeof(display_name), "%s_UEID_%05ld", raw_metric_name, (long)display_ue_id);
             }

             if (msg_frm_1->meas_data_lst_len == 0 || i >= msg_frm_1->meas_data_lst[0].meas_record_len) break;
             {
                 meas_record_lst_t const r_item = msg_frm_1->meas_data_lst[0].meas_record_lst[i];
                 if (r_item.value == REAL_MEAS_VALUE) {
                     printf("      * [RAW] UE: %-10ld | Metric: %-55s | Type: %-7s | Value: %12.6f\n", (long)display_ue_id, display_name, "REAL", r_item.real_val);
                 if (strstr(raw_metric_name, "DRB.UEThpDl.UEID") || strstr(raw_metric_name, "DRB.PdcpSduBitRateDl.UEID")) { g_brate_dl_kbps[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.BitRateUl.UEID")) { g_brate_ul_kbps[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.RetxRateUl.UEID")) { g_retx_rate_ul[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.SpecEffDl.UEID")) { g_spec_eff_dl[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.UlDlRatio.UEID")) { g_ul_dl_ratio[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.BlerComposite.UEID")) { g_bler_composite[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.HarqErrRateDl.UEID")) { g_harq_err_rate_dl[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "TB.TotNbrDl.1.UEID")) { g_total_tx_dl[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "TB.TotNbrDlInitial.UEID")) { g_total_init_tx_dl[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "TB.ErrTotalNbrDl.1.UEID")) { g_retx_rate_dl[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "RRU.PrbUsedDl.UEID")) { g_rb_util_dl[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "RRU.PrbUsedUl.UEID")) { g_rb_util_ul[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.McsAsymmetry.UEID")) { g_mcs_asymmetry[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.RlcLossTx.UEID")) { g_rlc_loss_tx[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.PdcpSduDelayDl.UEID")) { g_rlc_hol_delay_ms[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.PdcpReorderRate.UEID")) { g_pdcp_reorder_rate[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 else if (strstr(raw_metric_name, "DRB.OverheadRatio.UEID")) { g_overhead_ratio[ue_idx] = r_item.real_val; has_net_kpis = true; }
                 }
                 else if (r_item.value == INTEGER_MEAS_VALUE) {
                     printf("      * [RAW] UE: %-10ld | Metric: %-55s | Type: %-7s | Value: %12ld\n", (long)display_ue_id, display_name, "INTEGER", (long)r_item.int_val);
                     if (strstr(raw_metric_name, "TB.ErrTotalNbrDl.1.UEID")) { g_retx_rate_dl[ue_idx] = (double)r_item.int_val; has_net_kpis = true; }
                     else if (strstr(raw_metric_name, "TB.TotNbrDl.1.UEID")) { g_total_tx_dl[ue_idx] = (double)r_item.int_val; has_net_kpis = true; }
                     else if (strstr(raw_metric_name, "TB.TotNbrDlInitial.UEID")) { g_total_init_tx_dl[ue_idx] = (double)r_item.int_val; has_net_kpis = true; }
                     else if (strstr(raw_metric_name, "RRU.PrbUsedDl.UEID")) { g_rb_util_dl[ue_idx] = (double)r_item.int_val; has_net_kpis = true; }
                 }
                 else if (r_item.value == NO_VALUE_MEAS_VALUE) 
                     printf("      * [RAW] UE: %-10ld | Metric: %-55s | Type: %-7s | Value: %12s\n", (long)display_ue_id, display_name, "NO_VAL", "---");
                 else 
                     printf("      * [RAW] UE: %-10ld | Metric: %-55s | Type: %-7s | Value: %12s\n", (long)display_ue_id, display_name, "OTHER", "---");
             }
        }

        if (has_net_kpis) {
            /* Derive BLER, HARQ, SE from raw counters */
            if (g_total_tx_dl[ue_idx] > 0)
                g_bler_composite[ue_idx] = g_retx_rate_dl[ue_idx] / g_total_tx_dl[ue_idx];
            if (g_total_init_tx_dl[ue_idx] > 0)
                g_harq_err_rate_dl[ue_idx] = g_retx_rate_dl[ue_idx] / g_total_init_tx_dl[ue_idx];
            /* SE [bps/Hz]: kbps*1000 / (PRBs * 720000 Hz) for NR 60kHz SCS */
            if (g_rb_util_dl[ue_idx] > 0 && g_brate_dl_kbps[ue_idx] > 0)
                g_spec_eff_dl[ue_idx] = (g_brate_dl_kbps[ue_idx] * 1000.0) / (g_rb_util_dl[ue_idx] * 720000.0);
            double rb_pct_dl = (g_rb_util_dl[ue_idx] / 139.0) * 100.0;
            double rb_pct_ul = (g_rb_util_ul[ue_idx] / 139.0) * 100.0;
            printf("  [Net KPIs | RNTI=0x%lx]\n", (long)display_ue_id);
            printf("    DL/UL brate:  %.2f / %.2f kbps\n", g_brate_dl_kbps[ue_idx], g_brate_ul_kbps[ue_idx]);
            printf("    Retx:         %.0f err / %.0f TX (BLER=%.3f)\n", g_retx_rate_dl[ue_idx], g_total_tx_dl[ue_idx], g_bler_composite[ue_idx]);
            printf("    RB util:      %.1f%% DL / %.1f%% UL\n", rb_pct_dl, rb_pct_ul);
            printf("    RLC loss:     %.6f   HoL: %.3f ms\n", g_rlc_loss_tx[ue_idx], g_rlc_hol_delay_ms[ue_idx]);
            printf("    PDCP reord:   %.6f   Overhead: %.6f\n", g_pdcp_reorder_rate[ue_idx], g_overhead_ratio[ue_idx]);

            printf("\n[UE %ld]\n", (long)display_ue_id);
            printf("BLER:                %.3f  (%.0f err / %.0f TX)\n", g_bler_composite[ue_idx], g_retx_rate_dl[ue_idx], g_total_tx_dl[ue_idx]);
            printf("Spectral Efficiency: %.4f bps/Hz\n", g_spec_eff_dl[ue_idx]);
            printf("HARQ Error Rate:     %.3f  (init BLER before retx)\n\n", g_harq_err_rate_dl[ue_idx]);
        }
    } /* end metric processing */
    printf("   --------------------------------------\n");
    
    // Process real writes to CSV and InfluxDB
    /* removed early-return: meas_info/data lengths differ by design in KPM v2 */
    if (msg_frm_1->meas_data_lst_len == 0) return;
    for (size_t i = 0; i < msg_frm_1->meas_info_lst_len; i++) {
         meas_type_t const mtype = msg_frm_1->meas_info_lst[i].meas_type;
         if (msg_frm_1->meas_data_lst_len == 0 || i >= msg_frm_1->meas_data_lst[0].meas_record_len) break;
         meas_record_lst_t const r_item = msg_frm_1->meas_data_lst[0].meas_record_lst[i];
         {
               if (mtype.type < END_MEAS_TYPE && g_meas_type_checkers[mtype.type] != NULL) g_meas_type_checkers[mtype.type](mtype, r_item, ue_id_ctx, ue_id_str, base_timestamp_us, buffers, buffer_count);
         }
    }
}

static void process_and_log_buffered_neighbor_reports(neighbor_report_buffer_t* buffers, size_t buffer_count, long long base_timestamp_us, int64_t ue_id_context, const char* current_ue_id_f1ap_tag) {
    long long timestamp_ms = base_timestamp_us / 1000;
    for (size_t i = 0; i < buffer_count; ++i) {
        neighbor_report_buffer_t* b = &buffers[i]; size_t num_to_log = (b->val_count < b->id_count) ? b->val_count : b->id_count;
        for (size_t j = 0; j < num_to_log; ++j) {
            if (b->neighbor_ids[j] == 9999) {
                continue;  // skip, we use L1M.RSRP instead
            } else {
                const char* metric_name = NULL;
                if (b->metric_type == 1) { // SINR
                metric_name = "L3NeighborSINR";
                    write_l3_sinr_data_to_influxdb(timestamp_ms, current_ue_id_f1ap_tag, b->ue_id, b->serving_cell_id, b->neighbor_ids[j], "L3Neighbor", b->values[j], ue_id_context);
                } else if (b->metric_type == 2) { // RSRP
                    metric_name = "L3NeighborRSRP";
                    write_l3_sinr_data_to_influxdb(timestamp_ms, current_ue_id_f1ap_tag, b->ue_id, b->serving_cell_id, b->neighbor_ids[j], "L3NeighborRSRP", b->values[j], ue_id_context);
                    if (rsrp_log_file) {
                        fprintf(rsrp_log_file, "%lld,%d,%d,neighbor,L3NeighborRSRP,%.2f,dBm\n",
                                timestamp_ms, b->ue_id, b->neighbor_ids[j], b->values[j]);
                    }
                }
                if (all_kpis_log_file && metric_name) {
                    fprintf(all_kpis_log_file, "%lld,%d,%d,%d,%s,%.2f,%s\n", timestamp_ms, b->ue_id, b->serving_cell_id, b->neighbor_ids[j], metric_name, b->values[j],
                    (strstr(metric_name,"RSRQ") != NULL ? "dB" : (strstr(metric_name,"RSRP") != NULL || strstr(metric_name,"RSSI") != NULL) ? "dBm" : "-"));
                }
            }
        }

        /* ── Best-neighbor comparison for RSRP buffers ── */
        if (b->metric_type == 2 && num_to_log > 0) {
            double best_rsrp = -999.0;
            int    best_cell = -1;
            for (size_t jj = 0; jj < num_to_log; ++jj) {
                if (b->neighbor_ids[jj] != 9999 && b->values[jj] > best_rsrp) {
                    best_rsrp = b->values[jj];
                    best_cell = b->neighbor_ids[jj];
                }
            }
            if (best_cell != -1) {
                int    uid      = b->ue_id;
                int    has_srv  = (uid > 0 && uid < RSRP_TRACK_MAX && g_serving_rsrp_valid[uid]);
                double srv_rsrp = has_srv ? g_serving_rsrp_tracked[uid] : -999.0;
                double delta    = has_srv ? (best_rsrp - srv_rsrp) : 0.0;
                int    ho_flag  = (has_srv && best_rsrp > srv_rsrp + 3.0) ? 1 : 0;
                /* Terminal output */
                if (has_srv) {
                    printf("  [NeighCmp UE=%d] Serving Cell %d RSRP=%.1f dBm | "
                           "Best neighbor Cell %d RSRP=%.1f dBm | Delta=%.1f dB%s\n",
                           uid, b->serving_cell_id, srv_rsrp,
                           best_cell, best_rsrp, delta,
                           ho_flag ? "  *** HO CANDIDATE ***" : "");
                } else {
                    printf("  [NeighCmp UE=%d] Best neighbor: Cell %d RSRP=%.1f dBm\n",
                           uid, best_cell, best_rsrp);
                }
                /* CSV output */
                if (neighbor_cmp_log_file) {
                    fprintf(neighbor_cmp_log_file,
                            "%lld,%d,%d,%.2f,%d,%.2f,%.2f,%d\n",
                            timestamp_ms, uid, b->serving_cell_id, srv_rsrp,
                            best_cell, best_rsrp, delta, ho_flag);
                }
            }
        }
    }
}

static void sm_cb_kpm(sm_ag_if_rd_t const* rd) 
{
    lock_guard(&g_mtx);
    assert(rd != NULL && rd->type == INDICATION_MSG_AGENT_IF_ANS_V0 && rd->ind.type == KPM_STATS_V3_0);

    long long ground_truth_timestamp_us = rd->ind.kpm.ind.hdr.kpm_ric_ind_hdr_format_1.collectStartTime;
    static int counter = 1;
    printf("\n=== Received KPM Indication #%d ===\n", counter++);

    kpm_ind_data_t const* ind = &rd->ind.kpm.ind;
    kpm_ind_msg_format_3_t const* msg_frm_3 = &ind->msg.frm_3;
    int64_t best_ue_id = 0;

    neighbor_report_buffer_t buffers[MAX_NEIGHBOR_BUFFERS];
    size_t buffer_count = 0;

    for (size_t i = 0; i < msg_frm_3->ue_meas_report_lst_len; i++) {
         ue_id_e2sm_t const ue_id_e2sm = msg_frm_3->meas_report_per_ue[i].ue_meas_report_lst;
         ue_id_e2sm_e const ue_type = ue_id_e2sm.type;

         ue_id_buffer[0] = '\0';
         best_ue_id = 0;

         if (ue_type < END_UE_ID_E2SM && g_ue_id_loggers[ue_type] != NULL) {
             best_ue_id = g_ue_id_loggers[ue_type](ue_id_e2sm);
         } else {
             best_ue_id = ue_id_e2sm.gnb_du.gnb_cu_ue_f1ap; 
         }

         log_kpm_measurements(&msg_frm_3->meas_report_per_ue[i].ind_msg_format_1, best_ue_id, ue_id_buffer, ground_truth_timestamp_us, buffers, &buffer_count);
         /* Show resolved IMSI and serving cell after metric processing */
         int64_t resolved_imsi = get_mapped_id(best_ue_id);
         int resolved_cell   = get_serving_cell_id(best_ue_id, (int)resolved_imsi);
         if (resolved_imsi > 0 && resolved_imsi != best_ue_id)
             printf("  -> UE IMSI: %lld | Serving Cell: %d\n", (long long)resolved_imsi, resolved_cell);
         else
             printf("  -> UE F1AP-ID: %lld | Serving Cell: %d\n", (long long)best_ue_id, resolved_cell);
         process_and_log_buffered_neighbor_reports(buffers, buffer_count, ground_truth_timestamp_us, best_ue_id, ue_id_buffer);

         for (size_t k = 0; k < buffer_count; ++k) free_neighbor_buffer_data(&buffers[k]);
         buffer_count = 0; 
    }
}

// KPM Subscription Building Functions
static test_info_lst_t filter_predicate(test_cond_type_e type, test_cond_e cond, int value) { test_info_lst_t dst={0}; dst.test_cond_type=type; dst.IsStat=TRUE_TEST_COND_TYPE; dst.test_cond=calloc(1,sizeof(test_cond_e)); assert(dst.test_cond); *dst.test_cond=cond; dst.test_cond_value=calloc(1,sizeof(test_cond_value_t)); assert(dst.test_cond_value); dst.test_cond_value->type=INTEGER_TEST_COND_VALUE; int64_t* v=calloc(1,sizeof(int64_t)); assert(v); *v=value; dst.test_cond_value->int_value=v; return dst;}
static label_info_lst_t fill_kpm_label(void){ label_info_lst_t l={0}; l.noLabel=ecalloc(1,sizeof(enum_value_e)); *l.noLabel=TRUE_ENUM_VALUE; return l;}
static kpm_act_def_format_1_t fill_act_def_frm_1(const ric_report_style_item_t* r){assert(r!=NULL); kpm_act_def_format_1_t d={0}; size_t sz=r->meas_info_for_action_lst_len; d.meas_info_lst_len=sz; d.meas_info_lst=calloc(sz,sizeof(meas_info_format_1_lst_t)); assert(d.meas_info_lst); for(size_t i=0;i<sz;i++){ meas_info_format_1_lst_t* m=&d.meas_info_lst[i]; m->meas_type.type=NAME_MEAS_TYPE; m->meas_type.name=copy_byte_array(r->meas_info_for_action_lst[i].name); m->label_info_lst_len=1; m->label_info_lst=ecalloc(1,sizeof(label_info_lst_t)); m->label_info_lst[0]=fill_kpm_label();} d.gran_period_ms=PERIOD_MS; d.cell_global_id=NULL;

    // Manually Inject Missing Metrics (Force gNB to calculate these if supported)
    const char* custom_metrics[] = {
        "DRB.PdcpSduBitRateUl.UEID", "DRB.PdcpSduDelayUl.UEID", 
        "RRU.PrbUsedDl", "CARR.PDSCHMCSDist.Bin1", "TB.ErrTotalNbrDl.1",
        "DRB.BitRateDl.UEID", "DRB.BitRateUl.UEID", "DRB.RetxRateDl.UEID",
        "DRB.RetxRateUl.UEID", "DRB.SpecEffDl.UEID", "DRB.UlDlRatio.UEID",
        "DRB.BlerComposite.UEID", "DRB.HarqErrRateDl.UEID",
        "DRB.RlcLossTx.UEID", "DRB.RlcHolDelayMs.UEID",
        "DRB.PdcpReorderRate.UEID", "DRB.OverheadRatio.UEID",
        "RRU.PrbUsedDl.UEID", "RRU.PrbUsedUl.UEID", "DRB.McsAsymmetry.UEID", "NR.RSRP.UEID",
        "NR.RSRQ.UEID", "NR.RSSI.UEID", "L3servingRSRQ", "L3servingRSSI",
        "L1M.RSSI.UEID", "Custom.RSSI.UEID"
    };
    size_t custom_sz = sizeof(custom_metrics)/sizeof(custom_metrics[0]);
    d.meas_info_lst = realloc(d.meas_info_lst, (sz + custom_sz) * sizeof(meas_info_format_1_lst_t));
    
    for(size_t i = 0; i < custom_sz; i++) {
        meas_info_format_1_lst_t* m = &d.meas_info_lst[sz + i];
        m->meas_type.type = NAME_MEAS_TYPE;
        byte_array_t ba = { .buf = (uint8_t*)strdup(custom_metrics[i]), .len = strlen(custom_metrics[i]) };
        m->meas_type.name = ba;
        m->label_info_lst_len = 1;
        m->label_info_lst = ecalloc(1, sizeof(label_info_lst_t));
        m->label_info_lst[0] = fill_kpm_label();
    }
    d.meas_info_lst_len = sz + custom_sz;

#if defined(KPM_V2_03) || defined(KPM_V3_00)
d.meas_bin_range_info_lst_len=0; d.meas_bin_info_lst=NULL;
#endif
return d;}
static kpm_act_def_t fill_report_style_4(const ric_report_style_item_t* r){assert(r!=NULL); assert(r->act_def_format_type==FORMAT_4_ACTION_DEFINITION); kpm_act_def_t d={0}; d.type=FORMAT_4_ACTION_DEFINITION; d.frm_4.matching_cond_lst_len=1; d.frm_4.matching_cond_lst=calloc(1,sizeof(matching_condition_format_4_lst_t)); assert(d.frm_4.matching_cond_lst); d.frm_4.matching_cond_lst[0].test_info_lst=filter_predicate(IsStat_TEST_COND_TYPE,LESSTHAN_TEST_COND,40); d.frm_4.action_def_format_1=fill_act_def_frm_1(r); return d;}
typedef kpm_act_def_t (*fill_kpm_act_def_t)(const ric_report_style_item_t*);
static fill_kpm_act_def_t g_fill_kpm_act_def[END_RIC_SERVICE_REPORT]={NULL,NULL,NULL,fill_report_style_4,NULL};
static kpm_sub_data_t gen_kpm_subs(const kpm_ran_function_def_t* rf){kpm_sub_data_t s={0}; s.ev_trg_def.type=FORMAT_1_RIC_EVENT_TRIGGER; s.ev_trg_def.kpm_ric_event_trigger_format_1.report_period_ms=PERIOD_MS; s.sz_ad=1; s.ad=calloc(1,sizeof(kpm_act_def_t)); assert(s.ad); bool f=false; ric_report_style_item_t* r=rf->ric_report_style_list; if(r!=NULL && r->report_style_type<END_RIC_SERVICE_REPORT && g_fill_kpm_act_def[r->report_style_type]!=NULL){*s.ad=g_fill_kpm_act_def[r->report_style_type](r); f=true;} if(!f){printf("No recognized KPM report style found.\n"); free(s.ad); s.ad=NULL; s.sz_ad=0;} return s;}
static int find_sm_idx(const sm_ran_function_t* rf,size_t c,int d){for(size_t i=0;i<c;i++){if(rf[i].id==d)return (int)i;} return -1;}

int main(int argc, char* argv[]) {
    if (curl_global_init(CURL_GLOBAL_ALL) != CURLE_OK) return 1;
    fr_args_t args = init_fr_args(argc, argv);
    init_xapp_api(&args); sleep(1);

    all_kpis_log_file = fopen(ALL_KPIS_LOG_FILENAME, "a");
    if (all_kpis_log_file) {
        fseek(all_kpis_log_file, 0, SEEK_END);
        if (ftell(all_kpis_log_file) == 0) {
            fprintf(all_kpis_log_file, "timestamp_ms,ue_id,serving_cell_id,neighbor_cell_id,metric_name,metric_value,unit\n");
        }
    }

    rsrp_log_file = fopen(RSRP_LOG_FILENAME, "a");
    if (rsrp_log_file) {
        fseek(rsrp_log_file, 0, SEEK_END);
        if (ftell(rsrp_log_file) == 0) {
            fprintf(rsrp_log_file, "timestamp_ms,ue_id,cell_id,cell_role,metric_type,value,unit\n");
        }
    }

    rsrq_log_file = fopen(RSRQ_LOG_FILENAME, "a");
    if (rsrq_log_file) {
        fseek(rsrq_log_file, 0, SEEK_END);
        if (ftell(rsrq_log_file) == 0) {
            fprintf(rsrq_log_file, "timestamp_ms,ue_id,serving_cell_id,neighbor_cell_id,metric_type,value,unit\n");
        }
    }

    neighbor_cmp_log_file = fopen(NEIGHBOR_CMP_LOG_FILENAME, "a");
    if (neighbor_cmp_log_file) {
        fseek(neighbor_cmp_log_file, 0, SEEK_END);
        if (ftell(neighbor_cmp_log_file) == 0) {
            fprintf(neighbor_cmp_log_file,
                "timestamp_ms,ue_id,serving_cell_id,serving_rsrp_dBm,best_neighbor_cell_id,best_neighbor_rsrp_dBm,delta_dB,handover_candidate\n");
        }
    }
    memset(g_serving_rsrp_tracked, 0, sizeof(g_serving_rsrp_tracked));
    memset(g_serving_rsrp_valid,   0, sizeof(g_serving_rsrp_valid));

    rssi_log_file = fopen(RSSI_LOG_FILENAME, "a");
    if (rssi_log_file) {
        fseek(rssi_log_file, 0, SEEK_END);
        if (ftell(rssi_log_file) == 0) {
            fprintf(rssi_log_file, "timestamp_ms,ue_id,serving_cell_id,neighbor_cell_id,metric_type,rssi_dbm\n");
        }
    }

    throughput_log_file = fopen(THROUGHPUT_LOG_FILENAME, "a");
    if (throughput_log_file) {
        fseek(throughput_log_file, 0, SEEK_END);
        if (ftell(throughput_log_file) == 0) {
            fprintf(throughput_log_file, "timestamp_ms,ue_id,serving_cell_id,neighbor_cell_id,metric_name,value\n");
        }
    }

    latency_log_file = fopen(LATENCY_LOG_FILENAME, "a");
    if (latency_log_file) {
        fseek(latency_log_file, 0, SEEK_END);
        if (ftell(latency_log_file) == 0) {
            fprintf(latency_log_file, "timestamp_ms,ue_id,serving_cell_id,neighbor_cell_id,metric_name,value_ms\n");
        }
    }

    e2_node_arr_xapp_t nodes = e2_nodes_xapp_api();
    defer({ free_e2_node_arr_xapp(&nodes); });
    if (nodes.len == 0) return 0;

    pthread_mutexattr_t attr; pthread_mutexattr_init(&attr); pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE); pthread_mutex_init(&g_mtx, &attr);
    const int KPM_ran_function_id = 2; sm_ans_xapp_t* handles = calloc(nodes.len, sizeof(sm_ans_xapp_t)); assert(handles);

    for (size_t i = 0; i < nodes.len; i++) {
         e2_node_connected_xapp_t* n = &nodes.n[i]; int idx = find_sm_idx(n->rf, n->len_rf, KPM_ran_function_id); if (idx < 0) continue;
         const kpm_ran_function_def_t* ran_func_def = &n->rf[idx].defn.kpm; kpm_sub_data_t sub = gen_kpm_subs(ran_func_def);
         if (sub.ad && sub.sz_ad) { sm_ans_xapp_t ans = report_sm_xapp_api(&n->id, KPM_ran_function_id, &sub, sm_cb_kpm); if (ans.success) printf("[xApp]: Subscribed to Node %zu\n", i); handles[i] = ans; }
         free_kpm_sub_data(&sub);
    }

    printf("Monitoring parameters... (Writing to CSV logs)\n");
    while (1) {
        sleep(60);
        lock_guard(&g_mtx); 
        if (all_kpis_log_file) fflush(all_kpis_log_file);
        if (rsrp_log_file) fflush(rsrp_log_file);
        if (rsrq_log_file) fflush(rsrq_log_file);
        if (neighbor_cmp_log_file) fflush(neighbor_cmp_log_file);
        if (rssi_log_file) fflush(rssi_log_file);
        if (throughput_log_file) fflush(throughput_log_file);
        if (latency_log_file) fflush(latency_log_file);
    }
    free(handles); return 0;
}
