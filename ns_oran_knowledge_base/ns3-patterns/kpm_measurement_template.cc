/**
 * @file kpm_measurement_template.cc
 * @brief C++ template for implementing NR measurement reporters in NS-O-RAN.
 *
 * This template follows the OranReporter pattern used in NS-O-RAN's
 * contrib/ns-o-ran/ module. It implements SS-RSRP, SS-SINR, and PRB-usage
 * measurement reporting to the Near-RT RIC via E2SM-KPM.
 *
 * Reference specs:
 *   - knowledge-base/03_nr_measurements_38215.md (SS-RSRP, SS-SINR definitions)
 *   - knowledge-base/02_lte_measurements_36214.md (RSRP, RSRQ definitions)
 *   - knowledge-base/04_gradfa_oran_xapp.md (KPM feature groups for xApp state)
 *
 * USAGE WITH GEMINI:
 *   Tell Gemini: "Use @knowledge-base/ns3-patterns/kpm_measurement_template.cc
 *   as the pattern for adding new measurements to NS-O-RAN reporters."
 */

// ============================================================================
// FILE: contrib/ns-o-ran/model/oran-report-nr-ue-ss-rsrp.h
// ============================================================================

#pragma once

#include "ns3/oran-reporter.h"
#include "ns3/object.h"
#include "ns3/ptr.h"

namespace ns3 {

class NrUePhy;
class OranDataRepository;

/**
 * NS-O-RAN reporter for NR UE SS-RSRP and SS-SINR measurements.
 *
 * Implements measurement reporting as defined in:
 *   - 3GPP TS 38.215 §5.1.1 (SS-RSRP)
 *   - 3GPP TS 38.215 §5.1.5 (SS-SINR)
 *
 * Reports to Near-RT RIC at configurable granularity period.
 * Maps to E2SM-KPM PM container fields: "SS-RSRP", "SS-SINR"
 */
class OranReportNrUeSsRsrp : public OranReporter
{
public:
    /**
     * Get the TypeId for this reporter.
     * Attributes:
     *   - GranularityPeriodMs: reporting interval [default 100ms]
     */
    static TypeId GetTypeId();

    OranReportNrUeSsRsrp();
    ~OranReportNrUeSsRsrp() override;

    /**
     * Generate the KPM measurement report.
     * Reads SS-RSRP and SS-SINR from the attached NrUePhy and
     * packages them into an OranReport.
     */
    Ptr<OranReport> GenerateReport() override;

    /**
     * Attach to the NR UE PHY layer to read measurements.
     */
    void SetNrUePhy(Ptr<NrUePhy> phy);

private:
    Ptr<NrUePhy> m_nrUePhy;       ///< NR UE PHY layer
    uint64_t     m_ueImsi;        ///< UE IMSI identifier
    uint16_t     m_ueRnti;        ///< UE RNTI (C-RNTI)
    uint16_t     m_cellId;        ///< Serving cell ID

    // Cached measurement values (updated in DoGenerateReport)
    double m_ssRsrp_dBm;          ///< SS-RSRP [dBm]
    double m_ssSinr_dB;           ///< SS-SINR [dB]
    double m_csrRsrp_dBm;         ///< CSI-RSRP [dBm]
    double m_dlPrbUsedFraction;   ///< DL PRB utilization [0..1]

    /**
     * Convert linear power [W] to SS-RSRP [dBm] per TS 38.215 §5.1.1.
     *
     * SS-RSRP_W = (1/N_SSS_RE) * Σ |SSS_RE_power_W|
     * SS-RSRP_dBm = 10*log10(SS-RSRP_W / 1e-3)
     */
    double ComputeSsRsrp(const std::vector<double>& sssPowerPerRe_W) const;

    /**
     * Convert to SS-SINR [dB] per TS 38.215 §5.1.5.
     *
     * SS-SINR_dB = SS-RSRP_dBm - noise_interference_per_RE_dBm
     */
    double ComputeSsSinr(double ssRsrp_W, double totalRxPower_W,
                         int nMeasurementRe) const;

    /**
     * Encode SS-RSRP for reporting per TS 38.215 Table 10.1.6.1-1.
     * Range: -156 dBm to -31 dBm, step 1 dB
     * Encoded = SS-RSRP + 156  (integer 0..127)
     */
    uint8_t EncodeSsRsrp(double ssRsrp_dBm) const;

    /**
     * Encode SS-SINR for reporting per TS 38.215 Table 10.1.16.1-1.
     * Range: -23 dB to +40 dB, step 0.5 dB
     * Encoded = 2 * (SS-SINR + 23)  (integer 0..127)
     */
    uint8_t EncodeSsSinr(double ssSinr_dB) const;
};

} // namespace ns3


// ============================================================================
// FILE: contrib/ns-o-ran/model/oran-report-nr-ue-ss-rsrp.cc
// ============================================================================

// #include "oran-report-nr-ue-ss-rsrp.h"
// #include "ns3/nr-ue-phy.h"
// #include "ns3/log.h"
// #include <cmath>
// #include <algorithm>

namespace ns3_impl {  // using a namespace alias for the template

// NS_LOG_COMPONENT_DEFINE ("OranReportNrUeSsRsrp");

//
// TypeId registration (matches NS-3 pattern)
//
/*
TypeId OranReportNrUeSsRsrp::GetTypeId()
{
    static TypeId tid = TypeId ("ns3::OranReportNrUeSsRsrp")
        .SetParent<OranReporter> ()
        .SetGroupName ("Oran")
        .AddConstructor<OranReportNrUeSsRsrp> ()
        .AddAttribute ("GranularityPeriodMs",
                       "Measurement reporting interval in milliseconds",
                       UintegerValue (100),
                       MakeUintegerAccessor (&OranReportNrUeSsRsrp::m_granularityMs),
                       MakeUintegerChecker<uint32_t> ())
    ;
    return tid;
}
*/

//
// SS-RSRP computation (per TS 38.215 §5.1.1)
//
double ComputeSsRsrp_impl(const std::vector<double>& sssPowerPerRe_W)
{
    if (sssPowerPerRe_W.empty()) return -156.0;  // minimum reportable

    // Linear average over SSS RE power contributions
    double sum = 0.0;
    for (double p : sssPowerPerRe_W) sum += p;
    double ssRsrp_W = sum / static_cast<double>(sssPowerPerRe_W.size());

    // Convert to dBm
    if (ssRsrp_W <= 0.0) return -156.0;
    return 10.0 * std::log10(ssRsrp_W / 1.0e-3);
}

//
// SS-SINR computation (per TS 38.215 §5.1.5)
//
double ComputeSsSinr_impl(double ssRsrp_W, double totalRxPower_W, int nRe)
{
    if (nRe <= 0 || totalRxPower_W <= 0) return -23.0;  // minimum

    double signalPower_W = ssRsrp_W;
    double interferenceNoise_W = totalRxPower_W / nRe - signalPower_W;

    if (interferenceNoise_W <= 0.0) interferenceNoise_W = 1.0e-20; // floor

    return 10.0 * std::log10(signalPower_W / interferenceNoise_W);
}

//
// RSRQ computation for LTE (per TS 36.214 §5.1.3)
//
double ComputeRsrq_impl(double rsrp_dBm, double rssi_dBm, int N_RB)
{
    // RSRQ_dB = 10*log10(N_RB) + RSRP_dBm - RSSI_dBm
    return 10.0 * std::log10(N_RB) + rsrp_dBm - rssi_dBm;
}

//
// Reporting encoding (per TS 38.215 Table 10.1.6.1-1)
//
uint8_t EncodeSsRsrp_impl(double ssRsrp_dBm)
{
    // Clamp to valid range [-156, -31] dBm, step 1 dB
    double clamped = std::max(-156.0, std::min(-31.0, ssRsrp_dBm));
    return static_cast<uint8_t>(std::round(clamped + 156.0));
}

uint8_t EncodeSsSinr_impl(double ssSinr_dB)
{
    // Clamp to valid range [-23, +40] dB, step 0.5 dB
    double clamped = std::max(-23.0, std::min(40.0, ssSinr_dB));
    return static_cast<uint8_t>(std::round(2.0 * (clamped + 23.0)));
}

uint8_t EncodeLteRsrp_impl(double rsrp_dBm)
{
    // LTE RSRP range: [-140, -44] dBm, step 1 dB
    double clamped = std::max(-140.0, std::min(-44.0, rsrp_dBm));
    return static_cast<uint8_t>(std::round(clamped + 140.0));
}

uint8_t EncodeLteRsrq_impl(double rsrq_dB)
{
    // LTE RSRQ range: [-19.5, -3] dB, step 0.5 dB
    double clamped = std::max(-19.5, std::min(-3.0, rsrq_dB));
    return static_cast<uint8_t>(std::round(2.0 * (clamped + 19.5)));
}

} // namespace ns3_impl


// ============================================================================
// GRADFA xAPP STATE COMPUTATION
// Reference: knowledge-base/04_gradfa_oran_xapp.md §3
// ============================================================================

/**
 * Compute GradFA observation state vector from KPM measurements.
 *
 * Maps 3GPP KPM measurements to the 15-dim state vector used in
 * ColO-RAN DRL xApps (GradFA paper §II.A).
 *
 * State: [d_eMBB, q_eMBB, f_eMBB, η_eMBB, σ_eMBB,
 *         d_URLLC, q_URLLC, f_URLLC, η_URLLC, σ_URLLC,
 *         d_mMTC, q_mMTC, f_mMTC, η_mMTC, σ_mMTC]
 */
struct SliceObservation {
    double demand;           // d_i: traffic load [0,1]
    double channel_quality;  // q_i: normalized SINR [0,1]
    double prb_fraction;     // f_i: PRB allocation fraction [0,1]
    double throughput_ratio; // η_i: achieved/target throughput [0,1]
    double sla_indicator;    // σ_i: SLA compliance {0,1}
};

/**
 * Normalize SS-SINR to channel quality feature [0,1].
 * Maps [-23 dB, +40 dB] → [0, 1]
 */
double NormalizeSinrToChannelQuality(double sinr_dB)
{
    static const double sinr_min = -23.0;
    static const double sinr_max = 40.0;
    return (sinr_dB - sinr_min) / (sinr_max - sinr_min);
}

/**
 * Compute throughput from PRB allocation using Shannon capacity.
 * Eq. (1) from GradFA paper.
 *
 * T_i = f_i * N_PRB * B_PRB * log2(1 + SINR_i) * u_i
 * u_i = min(1, 1.5 * d_i)
 */
double ComputeSliceThroughput(double prb_frac, double sinr_linear,
                               double demand, double N_PRB, double B_PRB_Hz)
{
    double utilization = std::min(1.0, 1.5 * demand);
    return prb_frac * N_PRB * B_PRB_Hz
         * std::log2(1.0 + sinr_linear)
         * utilization;
}

/**
 * Compute slice latency from congestion level.
 * Eq. (2) from GradFA paper.
 *
 * L_i = L_base_i * exp(0.8 * max(d_i/f_i - 0.5, 0))
 */
double ComputeSliceLatency(double demand, double prb_frac,
                            double base_latency_ms)
{
    double congestion = std::max(0.0, demand / prb_frac - 0.5);
    return base_latency_ms * std::exp(0.8 * congestion);
}


// ============================================================================
// FLEXRIC xAPP SUBSCRIPTION TEMPLATE
// Reference: knowledge-base/04_gradfa_oran_xapp.md §7
// ============================================================================

/*
 * FlexRIC xApp: KPM subscription and state extraction
 *
 * File: contrib/flexric/examples/xapp_nr_kpm_state.c
 *
 * // Subscribe to KPM measurements
 * sm_ans_xapp_t* kpm_handle = report_sm_xapp_api(
 *     &e2_nodes[0],           // E2 node (gNB)
 *     SM_KPM_ID,
 *     &kpm_sub,               // subscription request
 *     kpm_indication_cb       // callback
 * );
 *
 * // In callback: extract state features
 * void kpm_indication_cb(sm_ag_if_rd_t const* rd) {
 *     kpm_ind_data_t* kpm = &rd->kpm_ind;
 *     for (int i = 0; i < kpm->hdr.nof_ue; i++) {
 *         ue_kpm_rpt_t* ue = &kpm->msg.ue_reports[i];
 *
 *         // Extract SS-SINR → channel quality feature q_i
 *         double sinr_dB = ue->meas.ss_sinr;
 *         state[i * 5 + 1] = NormalizeSinrToChannelQuality(sinr_dB);
 *
 *         // Extract PRB fraction → f_i
 *         state[i * 5 + 2] = (double)ue->meas.dl_prb_used / N_PRB_TOTAL;
 *
 *         // Extract throughput ratio → η_i
 *         state[i * 5 + 3] = ue->meas.dl_thp_mbps / target_thp_mbps;
 *
 *         // SLA compliance → σ_i
 *         state[i * 5 + 4] = (latency_ms <= l_max && plr <= plr_max) ? 1.0 : 0.0;
 *     }
 * }
 */
