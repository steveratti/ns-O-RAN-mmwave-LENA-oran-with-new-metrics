/* -*-  Mode: C++; c-file-style: "gnu"; indent-tabs-mode:nil; -*- */
#ifndef JAMMER_H
#define JAMMER_H

/*
 * ════════════════════════════════════════════════════════════════════════════
 *  jammer.h  –  Self-contained CW Barrage Jammer for ns-O-RAN mmWave-LENA
 * ════════════════════════════════════════════════════════════════════════════
 *
 *  Drop this header next to your scratch scenario.  In your scenario add:
 *
 *    #include "jammer.h"   // ← one line replaces ~200 lines of jammer code
 *
 *  Then call in main(), AFTER InstallEnbDevice() and InstallMcUeDevice():
 *
 *    InjectJammer(mmWaveEnbDevs, lteEnbDevs, ueNodes,
 *                 jammerEnabled,
 *                 jammerX, jammerY, jammerPowerDbm,
 *                 jammerStart, jammerStop,
 *                 centerFrequency, bandwidth);
 *
 *  NO system-file modifications required.
 *  The channel is retrieved via the ns-3 attribute system (Solution A below).
 *  If the attribute is not registered in your build, Solution B is documented
 *  inside InjectJammer() – it is a 1-line addition to mmwave-helper.h only.
 *
 * ════════════════════════════════════════════════════════════════════════════
 *  PAPER REFERENCES (cited in code below)
 * ════════════════════════════════════════════════════════════════════════════
 *
 *  [R1] M. Polese et al., "Understanding O-RAN," IEEE COMST, vol. 25, 2023.
 *       DOI: 10.1109/COMST.2023.3239220
 *       → O-RAN architecture, near-RT RIC, E2, KPM service model.
 *
 *  [R2] M. Polese et al., "End-to-End Simulation of 5G mmWave Networks,"
 *       IEEE COMST, vol. 20, 2018. DOI: 10.1109/COMST.2018.2828880
 *       → mmWave-LENA NS-3 module: MmWaveHelper, MmWaveSpectrumPhy, channel.
 *
 *  [R3] L. Bonati et al., "Intelligence and Learning in O-RAN,"
 *       IEEE Commun. Magazine, vol. 59, 2021. DOI: 10.1109/MCOM.001.2001120
 *       → xApp programming model, E2SM-KPM.
 *
 *  [R4] O-RAN WG3 E2SM-KPM v2.0.3 (2021)
 *       → KPIs: NR.RSRP, DRB.EffSinrDl, L3.ServingCell.SINR3gpp,
 *         DRB.BlerComposite, DRB.BitRateDl, RRU.PrbUsedDl.
 *
 *  [R5] A. Lacava et al., "Programmable and Customized Intelligence …,"
 *       IEEE TMC, vol. 22, 2023. DOI: 10.1109/TMC.2022.3169881
 *       → Scenario-zero EN-DC Option 3A setup that this header extends.
 *
 *  [R6] M. Lichtman et al., "5G NR Jamming, Spoofing, and Sniffing,"
 *       ICC Workshops, 2018. DOI: 10.1109/ICCW.2018.8403769
 *       → Taxonomy of jammer types; justification of barrage model.
 *
 *  [R7] V. Marojevic et al., "Performance Analysis of a UAV System …,"
 *       VTC, 2018.
 *       → Flat-PSD WaveformGenerator jammer model in NS-3.
 *
 *  [R8] 3GPP TS 38.215 v17.3.0: "NR – Physical Layer Measurements"
 *       → Defines RSRP/SINR distinction exploited by Loophole 2.
 *
 * ════════════════════════════════════════════════════════════════════════════
 *  LOOPHOLES IN THE KPM xApp EXPLOITED BY THIS JAMMER
 * ════════════════════════════════════════════════════════════════════════════
 *
 *  LOOPHOLE 1 – No "jammer present" flag in E2SM-KPM [R4]
 *    A jammer looks identical to deep fading unless temporal anomaly
 *    detection is applied to DRB.EffSinrDl.
 *    EXPLOIT (jammer_localizer.py): baseline subtraction reveals abrupt,
 *    simultaneous, cross-UE SINR drop characteristic of a jammer.
 *
 *  LOOPHOLE 2 – RSRP vs SINR asymmetry [R8]
 *    Barrage jammer raises noise floor → SINR degrades, RSRP stays stable.
 *    The xApp logs both but never computes their difference.
 *    EXPLOIT: delta = baseline_SINR - jammed_SINR is monotonically related
 *    to inverse-square distance from jammer.
 *
 *  LOOPHOLE 3 – Serving vs neighbor SINR not cross-correlated
 *    Jammer degrades both serving and neighbor SINR equally at a UE.
 *    EXPLOIT: if delta_neighbor ≈ delta_serving, jammer is near THAT UE.
 *
 *  LOOPHOLE 4 – VND.InterferencePowerDl logged but never thresholded
 *    Spikes in interference power are never used to trigger RIC control.
 *    EXPLOIT: simple threshold gives a real-time jammer-onset detector.
 *
 *  LOOPHOLE 5 – VND.UE.x/y.UEID logged but unused for localization
 *    NS-3 ground-truth UE positions are emitted as KPMs but never used.
 *    EXPLOIT: jammer_localizer.py uses them as weights in Algorithm A.
 *
 * ════════════════════════════════════════════════════════════════════════════
 *  JAMMER MODEL: Continuous-Wave (CW) Barrage [R6, R7]
 * ════════════════════════════════════════════════════════════════════════════
 *
 *  WHY CW BARRAGE:
 *    • Worst-case threat for 5G NR: covers full band, needs no pilot knowledge.
 *    • 100% duty cycle → maximum average interference power.
 *    • No pilot spoofing → RSRP stable, SINR degrades (Loophole 2 exploited).
 *
 *  HOW IT WORKS (Steps 1-7 inside InjectJammer()):
 *    1. Retrieve the shared SpectrumChannel used by all mmWave gNBs + UEs.
 *    2. Create a jammer Node at (jamX, jamY, 1.5 m) with ConstantPosition.
 *    3. Build a flat PSD: 100 sub-bands × 200 kHz = 20 MHz at 3.5 GHz.
 *    4. Attach a WaveformGenerator (Period=1ms, DutyCycle=1.0) to that channel.
 *    5. Get the WaveformGenerator Ptr for scheduling.
 *    6. Schedule ON @ jammerStart s, OFF @ jammerStop s.
 *    7. Write jammer_ground_truth.csv for jammer_localizer.py.
 *    +  Write gnb_positions.csv and network_layout.csv for the localizer.
 *
 * ════════════════════════════════════════════════════════════════════════════
 */

/* ─── Required ns-3 / C++ includes ─────────────────────────────────────── */
#include <ns3/node-container.h>
#include <ns3/waveform-generator.h>
#include <ns3/non-communicating-net-device.h>
#include <ns3/uniform-planar-array.h>

namespace ns3 {

class JammerWaveformGenerator : public WaveformGenerator {
public:
  static TypeId GetTypeId(void) {
    static TypeId tid = TypeId("ns3::JammerWaveformGenerator")
      .SetParent<WaveformGenerator>()
      .AddConstructor<JammerWaveformGenerator>();
    return tid;
  }
  JammerWaveformGenerator() {}
  void SetPhasedArrayModel(Ptr<PhasedArrayModel> array) { m_array = array; }
  Ptr<Object> GetAntenna(void) const override { 
      if (m_array) return m_array;
      return WaveformGenerator::GetAntenna();
  }
private:
  Ptr<PhasedArrayModel> m_array;
};

} // namespace ns3
#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/mobility-module.h"
#include "ns3/spectrum-module.h"
#include "ns3/waveform-generator.h"
#include "ns3/waveform-generator-helper.h"
#include "ns3/mmwave-helper.h"
#include "ns3/lte-helper.h"
#include <ns3/lte-ue-net-device.h>
#include "../src/mmwave/model/mmwave-phy.h"
#include "../src/mmwave/model/mmwave-spectrum-phy.h"
#include "../src/mmwave/model/mmwave-enb-phy.h"
#include <ns3/mmwave-enb-net-device.h>
#include <ns3/mc-ue-net-device.h>
#include <ns3/lte-enb-net-device.h>

#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>

namespace jammer_ns {   /* own namespace – avoids any symbol clash */

using namespace ns3;
using namespace mmwave;

/* ══════════════════════════════════════════════════════════════════════════
 *  DbmToW  –  dBm → Watts
 * ══════════════════════════════════════════════════════════════════════════ */
inline double DbmToW(double dBm)
{
    return std::pow(10.0, (dBm - 30.0) / 10.0);
}

/* ══════════════════════════════════════════════════════════════════════════
 *  CreateJammerPsd
 *
 *  Builds a flat (barrage) PSD over [Fc - BW/2, Fc + BW/2] Hz.
 *  The sub-band layout MUST match MmWavePhyMacCommon defaults so the
 *  jammer's SpectrumValue is compatible with the UE receiver SpectrumModel.
 *
 *  Defaults: Fc = 3.5 GHz, BW = 20 MHz → 100 sub-bands × 200 kHz.
 *  If you change CenterFrequency or Bandwidth GlobalValues in the scenario,
 *  pass the updated values here; nSubBands = BW / 200e3 is auto-computed.
 *
 *  Reference: [R7] (flat-PSD WaveformGenerator jammer in NS-3)
 * ══════════════════════════════════════════════════════════════════════════ */
inline Ptr<SpectrumValue>
CreateJammerPsd(double centerFreqHz, double bandwidthHz, double powerWatts)
{
    const double   subBandWidth = 200e3;                          /* Hz per sub-band */
    const uint32_t nSubBands    = (uint32_t)(bandwidthHz / subBandWidth);
    const double   fLow         = centerFreqHz - bandwidthHz / 2.0;

    Bands bands;
    bands.reserve(nSubBands);
    for (uint32_t k = 0; k < nSubBands; ++k) {
        BandInfo bi;
        bi.fl = fLow + k * subBandWidth;
        bi.fh = bi.fl + subBandWidth;
        bi.fc = (bi.fl + bi.fh) / 2.0;
        bands.push_back(bi);
    }

    Ptr<SpectrumModel> model = Create<SpectrumModel>(bands);
    Ptr<SpectrumValue>  psd   = Create<SpectrumValue>(model);

    double psdPerHz = powerWatts / bandwidthHz;   /* uniform W/Hz */
    for (uint32_t k = 0; k < nSubBands; ++k)
        (*psd)[k] = psdPerHz;

    return psd;
}

/* ══════════════════════════════════════════════════════════════════════════
 *  WriteJammerGroundTruth
 *
 *  Writes the true jammer position to  jammer_ground_truth.csv  so that
 *  jammer_localizer.py can compute localization error (Loophole 5 exploit).
 *
 *  Columns: jammer_x, jammer_y, jammer_power_dbm, jammer_start_s, jammer_stop_s
 * ══════════════════════════════════════════════════════════════════════════ */
inline void
WriteJammerGroundTruth(double x, double y,
                       double powerDbm,
                       double startS, double stopS)
{
    std::ofstream f("jammer_ground_truth.csv", std::ios::out | std::ios::trunc);
    f << "jammer_x,jammer_y,jammer_power_dbm,jammer_start_s,jammer_stop_s\n";
    f << x << "," << y << "," << powerDbm << ","
      << startS << "," << stopS << "\n";
    f.close();
    NS_LOG_UNCOND("[JAMMER] jammer_ground_truth.csv written"
                  << "  x=" << x << " y=" << y
                  << " power=" << powerDbm << " dBm"
                  << "  active=[" << startS << ", " << stopS << "] s");
}

/* ══════════════════════════════════════════════════════════════════════════
 *  WriteGnbPositions
 *
 *  Writes mmWave gNB cell IDs and (x,y,z) to  gnb_positions.csv.
 *  Used by jammer_localizer.py Algorithm B (multilateration) and Algorithm C
 *  (gradient-boosting ML with geometry features).
 * ══════════════════════════════════════════════════════════════════════════ */
inline void
WriteGnbPositions(NetDeviceContainer& mmWaveEnbDevs)
{
    std::ofstream f("gnb_positions.csv", std::ios::out | std::ios::trunc);
    f << "cell_id,x,y,z\n";

    NS_LOG_UNCOND("[INFO] ── mmWave gNB Positions ─────────────────────────────");
    NS_LOG_UNCOND(std::left
                  << std::setw(10) << "CellID"
                  << std::setw(12) << "X [m]"
                  << std::setw(12) << "Y [m]"
                  << std::setw(10) << "Z [m]");

    for (uint32_t i = 0; i < mmWaveEnbDevs.GetN(); ++i) {
        Ptr<MmWaveEnbNetDevice> dev =
            mmWaveEnbDevs.Get(i)->GetObject<MmWaveEnbNetDevice>();
        if (!dev) continue;
        Vector pos = dev->GetNode()->GetObject<MobilityModel>()->GetPosition();
        f << dev->GetCellId() << ","
          << pos.x << "," << pos.y << "," << pos.z << "\n";
        NS_LOG_UNCOND(std::left
                      << std::setw(10) << dev->GetCellId()
                      << std::setw(12) << pos.x
                      << std::setw(12) << pos.y
                      << std::setw(10) << pos.z);
    }
    f.close();
    NS_LOG_UNCOND("[INFO] gnb_positions.csv written.");
}

/* ══════════════════════════════════════════════════════════════════════════
 *  WriteNetworkLayout
 *
 *  Writes a single combined  network_layout.csv  containing EVERY node in
 *  the simulation with its type, ID, and initial position.
 *
 *  Columns:
 *    node_type  – "gnb_mmwave" | "gnb_lte" | "ue" | "jammer"
 *    node_id    – cell ID (gNB), IMSI (UE), 0 (jammer)
 *    x, y, z    – metres
 *    extra      – power_dbm (jammer), "mobile" (UE), "" (gNB)
 *
 *  Consumed by jammer_localizer.py for:
 *    • spatial map plot (shows all nodes at a glance)
 *    • terminal summary table (gNBs, UEs, estimates in one view)
 *
 *  Also echoes a human-readable table to NS_LOG_UNCOND at startup so the
 *  researcher can verify node placement before the simulation runs.
 * ══════════════════════════════════════════════════════════════════════════ */
inline void
WriteNetworkLayout(NetDeviceContainer& mmWaveEnbDevs,
                   NetDeviceContainer& lteEnbDevs,
                   NodeContainer&      ueNodes,
                   bool   jammerEnabled,
                   double jammerX, double jammerY,
                   double jammerPowerDbm)
{
    std::ofstream f("network_layout.csv", std::ios::out | std::ios::trunc);
    f << "node_type,node_id,x,y,z,extra\n";

    /* ── Console header ──────────────────────────────────────────────── */
    NS_LOG_UNCOND("");
    NS_LOG_UNCOND("╔══════════════════════════════════════════════════════════╗");
    NS_LOG_UNCOND("║           NETWORK LAYOUT  –  Initial Positions          ║");
    NS_LOG_UNCOND("╚══════════════════════════════════════════════════════════╝");
    NS_LOG_UNCOND(std::left
                  << std::setw(14) << "Type"
                  << std::setw(10) << "ID"
                  << std::setw(12) << "X [m]"
                  << std::setw(12) << "Y [m]"
                  << std::setw(10) << "Z [m]"
                  << "Extra");

    /* ── mmWave gNBs ─────────────────────────────────────────────────── */
    for (uint32_t i = 0; i < mmWaveEnbDevs.GetN(); ++i) {
        Ptr<MmWaveEnbNetDevice> dev =
            mmWaveEnbDevs.Get(i)->GetObject<MmWaveEnbNetDevice>();
        if (!dev) continue;
        Vector pos = dev->GetNode()->GetObject<MobilityModel>()->GetPosition();
        f << "gnb_mmwave," << dev->GetCellId() << ","
          << pos.x << "," << pos.y << "," << pos.z << ",\n";
        NS_LOG_UNCOND(std::left
                      << std::setw(14) << "gNB-mmWave"
                      << std::setw(10) << dev->GetCellId()
                      << std::setw(12) << pos.x
                      << std::setw(12) << pos.y
                      << std::setw(10) << pos.z
                      << "Fc=3.5GHz BW=20MHz");
    }

    /* ── LTE anchor eNB(s) ───────────────────────────────────────────── */
    for (uint32_t i = 0; i < lteEnbDevs.GetN(); ++i) {
        Ptr<LteEnbNetDevice> dev =
            lteEnbDevs.Get(i)->GetObject<LteEnbNetDevice>();
        if (!dev) continue;
        Vector pos = dev->GetNode()->GetObject<MobilityModel>()->GetPosition();
        f << "gnb_lte," << dev->GetCellId() << ","
          << pos.x << "," << pos.y << "," << pos.z << ",\n";
        NS_LOG_UNCOND(std::left
                      << std::setw(14) << "gNB-LTE"
                      << std::setw(10) << dev->GetCellId()
                      << std::setw(12) << pos.x
                      << std::setw(12) << pos.y
                      << std::setw(10) << pos.z
                      << "anchor (EN-DC)");
    }

    /* ── UEs ─────────────────────────────────────────────────────────── */
    NS_LOG_UNCOND("──────────────────────────────────────────────────────────");
    for (uint32_t u = 0; u < ueNodes.GetN(); ++u) {
        Ptr<Node> node = ueNodes.Get(u);
        Vector    pos  = node->GetObject<MobilityModel>()->GetPosition();

        /* Walk device list to find IMSI from McUeNetDevice */
        uint64_t imsi = 0;
        for (uint32_t d = 0; d < node->GetNDevices(); ++d) {
            Ptr<McUeNetDevice> mc =
                node->GetDevice(d)->GetObject<McUeNetDevice>();
            if (mc) { imsi = mc->GetImsi(); break; }
        }

        f << "ue," << imsi << ","
          << pos.x << "," << pos.y << "," << pos.z << ",mobile\n";
        NS_LOG_UNCOND(std::left
                      << std::setw(14) << "UE"
                      << std::setw(10) << imsi
                      << std::setw(12) << std::fixed
                                       << std::setprecision(1) << pos.x
                      << std::setw(12) << pos.y
                      << std::setw(10) << pos.z
                      << "RandomWalk2d");
    }

    /* ── Jammer ──────────────────────────────────────────────────────── */
    NS_LOG_UNCOND("──────────────────────────────────────────────────────────");
    if (jammerEnabled) {
        f << "jammer,0," << jammerX << "," << jammerY << ",1.5,"
          << jammerPowerDbm << "dBm\n";
        NS_LOG_UNCOND(std::left
                      << std::setw(14) << "JAMMER"
                      << std::setw(10) << "-"
                      << std::setw(12) << jammerX
                      << std::setw(12) << jammerY
                      << std::setw(10) << "1.5"
                      << jammerPowerDbm << " dBm  CW barrage [R6,R7]");
    } else {
        NS_LOG_UNCOND("  (jammer disabled – JammerEnabled=false)");
    }
    NS_LOG_UNCOND("══════════════════════════════════════════════════════════");

    f.close();
    NS_LOG_UNCOND("[INFO] network_layout.csv written  ("
                  << mmWaveEnbDevs.GetN() << " mmWave gNBs, "
                  << lteEnbDevs.GetN()    << " LTE eNBs, "
                  << ueNodes.GetN()       << " UEs"
                  << (jammerEnabled ? ", 1 jammer" : "") << ")");
}

/* ══════════════════════════════════════════════════════════════════════════
 *  InjectJammer   ←  THE ONE FUNCTION YOU CALL FROM main()
 *
 *  Parameters
 *  ──────────
 *  mmWaveEnbDevs  – NetDeviceContainer from mmwaveHelper->InstallEnbDevice()
 *  lteEnbDevs     – NetDeviceContainer from lteHelper->InstallEnbDevice()
 *  ueNodes        – NodeContainer of all McUE nodes
 *  jammerEnabled  – toggle; if false only writes layout CSV, no RF node
 *  jammerX/Y      – jammer position [m]
 *  jammerPowerDbm – TX power [dBm]
 *  jammerStart    – simulation time when jammer turns ON [s]
 *  jammerStop     – simulation time when jammer turns OFF [s]
 *  centerFreqHz   – carrier centre frequency [Hz]  (default 3.5e9)
 *  bandwidthHz    – channel bandwidth [Hz]          (default 20e6)
 *
 *  Writes three CSVs (always):
 *    gnb_positions.csv       – mmWave gNB cell IDs + positions
 *    network_layout.csv      – all gNBs + UEs + jammer
 *    jammer_ground_truth.csv – true jammer position (if enabled)
 *
 *  Channel retrieval — NO system-file edits required
 *  ───────────────────────────────────────────────────
 *  Uses the standard ns-3 NetDevice base-class API:
 *    mmWaveEnbDevs.Get(0)->GetChannel()   ← pure-virtual in ns3::NetDevice
 *  Every NetDevice must implement this.  The returned Ptr<Channel> is
 *  DynamicCast to SpectrumChannel (which MultiModelSpectrumChannel IS-A).
 *
 *  Methods that do NOT exist in this ns-O-RAN ns3.42 build
 *  (kept for reference so you don't waste time trying them):
 *    • dlPhy->GetAttribute("Channel", ...) → NS_FATAL (attr not registered)
 *    • MmWaveSpectrumPhy::GetChannel()     → compile error (no public getter)
 *    • MmWaveHelper::GetChannel()          → compile error (method absent)
 * ══════════════════════════════════════════════════════════════════════════ */
inline void
InjectJammer(Ptr<MmWaveHelper>   mmwaveHelper,
             NetDeviceContainer& mmWaveEnbDevs,
             NetDeviceContainer& lteEnbDevs,
             NodeContainer&      ueNodes,
             bool   jammerEnabled,
             double jammerX,       double jammerY,
             double jammerPowerDbm,
             double jammerStart,   double jammerStop,
             double centerFreqHz  = 3.5e9,
             double bandwidthHz   = 20e6)
{
    /* ── Always write the layout CSVs first ───────────────────────────── */
    WriteGnbPositions(mmWaveEnbDevs);
    WriteNetworkLayout(mmWaveEnbDevs, lteEnbDevs, ueNodes,
                       jammerEnabled, jammerX, jammerY, jammerPowerDbm);

    if (!jammerEnabled) {
        NS_LOG_UNCOND("[JAMMER] Disabled (JammerEnabled=false) – "
                      "no RF node injected.");
        return;
    }

    /* ════════════════════════════════════════════════════════════════════
     *  Step 1 – Retrieve the shared SpectrumChannel
     *
     *  Use the standard ns-3 NetDevice base-class API:
     *    NetDevice::GetChannel()  ←  pure-virtual, EVERY device implements it
     *
     *  This is completely separate from the two approaches that fail in
     *  this ns-O-RAN ns3.42 build:
     *    ✗ dlPhy->GetAttribute("Channel",…) → NS_FATAL (attr not registered)
     *    ✗ MmWaveSpectrumPhy::GetChannel()  → compile error
     *    ✗ MmWaveHelper::GetChannel()       → compile error
     *
     *  MmWaveEnbNetDevice inherits ns3::NetDevice and overrides GetChannel()
     *  to return the Ptr<SpectrumChannel> (stored as MultiModelSpectrumChannel).
     *  DynamicCast<SpectrumChannel> gives us the typed pointer the
     *  WaveformGeneratorHelper needs.
     * ════════════════════════════════════════════════════════════════════ */
    Ptr<SpectrumChannel> jamChan = mmwaveHelper->GetChannel(0);
    NS_ASSERT_MSG(jamChan,
                  "[JAMMER] GetChannel() returned null.  "
                  "Confirm mmwave-helper.h has the GetChannel() getter.");

    NS_LOG_UNCOND("[JAMMER] SpectrumChannel retrieved via MmWaveHelper::GetChannel().");

    /* ════════════════════════════════════════════════════════════════════
     *  Step 2 – Create jammer Node with fixed position
     * ════════════════════════════════════════════════════════════════════ */
    NodeContainer jammerNodes;
    jammerNodes.Create(1);

    Ptr<ListPositionAllocator> posAlloc = CreateObject<ListPositionAllocator>();
    posAlloc->Add(Vector(jammerX, jammerY, 1.5));   /* 1.5 m = ground-level TX */

    MobilityHelper mob;
    mob.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    mob.SetPositionAllocator(posAlloc);
    mob.Install(jammerNodes);

    NS_LOG_UNCOND("[JAMMER] Node placed at (" << jammerX
                  << ", " << jammerY << ", 1.5) m");

    /* ════════════════════════════════════════════════════════════════════
     *  Step 3 – Build flat PSD matching the mmWave carrier  [R7]
     *
     *  100 sub-bands × 200 kHz = 20 MHz @ 3.5 GHz
     *  (matches MmWavePhyMacCommon defaults; auto-computed from args)
     * ════════════════════════════════════════════════════════════════════ */
    double             jamPowerW = DbmToW(jammerPowerDbm);
    Ptr<SpectrumValue> txPsd     = CreateJammerPsd(centerFreqHz,
                                                   bandwidthHz,
                                                   jamPowerW);
    NS_LOG_UNCOND("[JAMMER] TX power = " << jamPowerW << " W  ("
                  << jammerPowerDbm << " dBm)   "
                  << "PSD/sub-band = " << (*txPsd)[0] << " W/Hz");

    /* ════════════════════════════════════════════════════════════════════
     *  Step 4 – Attach JammerWaveformGenerator to the shared channel  [R7]
     * ════════════════════════════════════════════════════════════════════ */
    NetDeviceContainer jammerDevs;
    for (uint32_t i = 0; i < jammerNodes.GetN(); ++i) {
        Ptr<Node> node = jammerNodes.Get(i);
        Ptr<NonCommunicatingNetDevice> dev = CreateObject<NonCommunicatingNetDevice>();
        Ptr<JammerWaveformGenerator> phy = CreateObject<JammerWaveformGenerator>();
        dev->SetPhy(phy);
        phy->SetMobility(node->GetObject<MobilityModel>());
        phy->SetDevice(dev);
        phy->SetTxPowerSpectralDensity(txPsd);
        phy->SetChannel(jamChan);
        dev->SetChannel(jamChan);
        phy->SetPeriod(MilliSeconds(1));
        phy->SetDutyCycle(1.0);
        
        Ptr<UniformPlanarArray> array = CreateObject<UniformPlanarArray>();
        array->SetNumColumns(1);
        array->SetNumRows(1);
        phy->SetPhasedArrayModel(array);

        node->AddDevice(dev);
        jammerDevs.Add(dev);
    }

    /* ════════════════════════════════════════════════════════════════════
     *  Step 5 – Get WaveformGenerator handle for scheduling
     * ════════════════════════════════════════════════════════════════════ */
    Ptr<WaveformGenerator> wfGen =
        jammerDevs.Get(0)
            ->GetObject<NonCommunicatingNetDevice>()
            ->GetPhy()
            ->GetObject<WaveformGenerator>();
    NS_ASSERT_MSG(wfGen,
                  "[JAMMER] WaveformGenerator Ptr is null after Install(). "
                  "Check that waveform-generator.h is included.");

    /* ════════════════════════════════════════════════════════════════════
     *  Step 6 – Schedule jammer ON / OFF
     * ════════════════════════════════════════════════════════════════════ */
    Simulator::Schedule(Seconds(jammerStart), &WaveformGenerator::Start, wfGen);
    Simulator::Schedule(Seconds(jammerStop),  &WaveformGenerator::Stop,  wfGen);
    NS_LOG_UNCOND("[JAMMER] Scheduled  ON @ " << jammerStart
                  << " s   OFF @ " << jammerStop << " s");

    /* ════════════════════════════════════════════════════════════════════
     *  Step 7 – Write ground-truth CSV for jammer_localizer.py
     * ════════════════════════════════════════════════════════════════════ */
    WriteJammerGroundTruth(jammerX, jammerY,
                           jammerPowerDbm,
                           jammerStart, jammerStop);

    NS_LOG_UNCOND("[JAMMER] Injection complete.  "
                  "Run jammer_localizer.py after the simulation finishes.");
}

} /* namespace jammer_ns */

/* ─── Bring the public API into the global namespace for convenience ─────
 *  This means you call InjectJammer(...) directly from main()
 *  without writing jammer_ns::InjectJammer(...) every time.            */
using jammer_ns::InjectJammer;
using jammer_ns::WriteGnbPositions;
using jammer_ns::WriteNetworkLayout;
using jammer_ns::WriteJammerGroundTruth;
using jammer_ns::CreateJammerPsd;
using jammer_ns::DbmToW;

#endif /* JAMMER_H */
