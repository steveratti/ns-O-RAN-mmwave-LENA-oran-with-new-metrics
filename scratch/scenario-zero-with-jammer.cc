/* -*-  Mode: C++; c-file-style: "gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2024 Orange Innovation Poland
 * Copyright (c) 2024 Orange Innovation Egypt
 *
 * Original authors: Andrea Lacava, Michele Polese, Argha Sen,
 *                   Kamil Kociszewski, Mostafa Ashraf
 *
 * Jammer extension: PhD research — "Exploiting E2SM-KPM Loopholes for
 * Jammer Detection and Localization in Open RAN Networks"
 *
 * MODIFICATION POLICY:
 *   - UE devices (McUeNetDevice): UNCHANGED
 *   - gNB devices (MmWaveEnbNetDevice, LteEnbNetDevice): UNCHANGED
 *   - Path-loss model (ThreeGppUmiStreetCanyonPropagationLossModel): UNCHANGED
 *   - Channel condition (ThreeGppUmiStreetCanyonChannelConditionModel): UNCHANGED
 *   - Mobility models: UNCHANGED
 *   - Only ADDED: jammer injection, ground-truth CSV logging, jammer GlobalValues
 *
 * Build:
 *   Copy this file and jammer.h to:
 *     ~/ns-O-RAN-flexric/mmwave-LENA-oran/scratch/
 *   Then:
 *     cd ~/ns-O-RAN-flexric/mmwave-LENA-oran
 *     ./ns3 run "scratch/scenario-zero-with-jammer \
 *       --ns3::JammerEnabled=true --ns3::N_Jammers=1 \
 *       --ns3::Jammer0Type=0 --ns3::Jammer0X=424 --ns3::Jammer0Y=326 \
 *       --ns3::Jammer0PowerDbm=30 --ns3::simTime=80 --ns3::N_Ues=15 \
 *       --ns3::N_MmWaveEnbNodes=4 --ns3::IntersideDistanceCells=200 \
 *       --ns3::enableE2FileLogging=true"
 *
 * Scenario matrix (see paper Table I):
 *   Baseline : JammerEnabled=false
 *   Scenario A: Type=0 (BARRAGE)  pos=(424,326) pwr=30dBm
 *   Scenario B: Type=0 (BARRAGE)  pos=(410,330) pwr=30dBm
 *   Scenario C: N_Jammers=2 Type0=0 pos0=(424,326) pwr0=30 Type1=2 pos1=(600,450) pwr1=25
 *   Scenario D: Type=4 (REACTIVE) pos=(424,326) pwr=30dBm
 *
 * References:
 *   [R1] Polese et al., IEEE Commun. Surveys Tuts., 2023
 *   [R2] Polese et al., IEEE J-SAC, 2017
 *   [R6] Lichtman et al., IEEE ICC Workshops, 2018
 *   [R7] Marojevic et al., IEEE VTC, 2018
 *   [R9] 3GPP TR 38.901 v16.1.0, 2020
 */

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
#include "ns3/applications-module.h"
#include "ns3/point-to-point-helper.h"
#include <ns3/lte-ue-net-device.h>
#include "ns3/mmwave-helper.h"
#include "ns3/epc-helper.h"
#include "ns3/mmwave-point-to-point-epc-helper.h"
#include "../src/mmwave/model/node-container-manager.h"
#include "ns3/lte-helper.h"
#include <sys/time.h>
#include <ctime>
#include <sys/types.h>
#include <iostream>
#include <stdlib.h>
#include <list>
#include <random>
#include <chrono>
#include <cmath>
#include <fstream>
#include "ns3/basic-energy-source-helper.h"
#include "ns3/mmwave-radio-energy-model-enb-helper.h"
#include "ns3/isotropic-antenna-model.h"

// ── JAMMER EXTENSION ──────────────────────────────────────────────────────────
#include "jammer.h"
// ─────────────────────────────────────────────────────────────────────────────

using namespace ns3;
using namespace mmwave;

// ── Original globals (UNCHANGED) ──────────────────────────────────────────────
std::map<uint64_t, uint16_t> imsi_cellid;
std::map<uint16_t, std::set<uint64_t>> imsi_list;
std::map<uint16_t, Ptr<Node>> cellid_node;
std::map<uint32_t, uint16_t> ue_cellid_usinghandover;
std::map<uint64_t, uint32_t> ueimsi_nodeid;
int ue_assoc_list[10] = {0};
double maxXAxis;
double maxYAxis;
bool esON_list[10] = {0};
double totalnewEnergyConsumption_storage[10] = {0};
double totaloldEnergyConsumption_storage[10] = {0};
double current_energy_consumption[10] = {0};
double curr_total_energy_consumption = 0;
double max_energy_consumption = 0;
double sum_curr_total_energy_consumption = 0;
int num_of_mmdev = 0;
// ─────────────────────────────────────────────────────────────────────────────

NS_LOG_COMPONENT_DEFINE("ScenarioZero");

// ── Original helper functions (UNCHANGED) ─────────────────────────────────────
void
PrintGnuplottableUeListToFile(std::string filename)
{
    std::ofstream outFile;
    outFile.open(filename.c_str(), std::ios_base::out | std::ios_base::trunc);
    if (!outFile.is_open()) { NS_LOG_ERROR("Can't open file " << filename); return; }
    for (NodeList::Iterator it = NodeList::Begin(); it != NodeList::End(); ++it) {
        Ptr<Node> node = *it;
        int nDevs = node->GetNDevices();
        for (int j = 0; j < nDevs; j++) {
            Ptr<LteUeNetDevice> uedev = node->GetDevice(j)->GetObject<LteUeNetDevice>();
            Ptr<MmWaveUeNetDevice> mmuedev = node->GetDevice(j)->GetObject<MmWaveUeNetDevice>();
            Ptr<McUeNetDevice> mcuedev = node->GetDevice(j)->GetObject<McUeNetDevice>();
            if (uedev) {
                Vector pos = node->GetObject<MobilityModel>()->GetPosition();
                outFile << "set label \"" << uedev->GetImsi() << "\" at " << pos.x << "," << pos.y
                        << " left font \"Helvetica,8\" textcolor rgb \"black\" front point pt 1 ps "
                           "0.3 lc rgb \"black\" offset 0,0" << std::endl;
            } else if (mmuedev) {
                Vector pos = node->GetObject<MobilityModel>()->GetPosition();
                outFile << "set label \"" << mmuedev->GetImsi() << "\" at " << pos.x << "," << pos.y
                        << " left font \"Helvetica,8\" textcolor rgb \"black\" front point pt 1 ps "
                           "0.3 lc rgb \"black\" offset 0,0" << std::endl;
            } else if (mcuedev) {
                Vector pos = node->GetObject<MobilityModel>()->GetPosition();
                outFile << "set label \"" << mcuedev->GetImsi() << "\" at " << pos.x << "," << pos.y
                        << " left font \"Helvetica,8\" textcolor rgb \"black\" front point pt 1 ps "
                           "0.3 lc rgb \"black\" offset 0,0" << std::endl;
            }
        }
    }
}

void
PrintGnuplottableEnbListToFile(uint64_t m_startTime)
{
    uint64_t timestamp = m_startTime + (uint64_t)Simulator::Now().GetMilliSeconds();
    std::string filename1 = "enbs.txt";
    std::string filename2 = "gnbs.txt";
    int mmnode_iterator = 0;
    curr_total_energy_consumption = 0;
    for (NodeList::Iterator it = NodeList::Begin(); it != NodeList::End(); ++it) {
        Ptr<Node> node = *it;
        int nDevs = node->GetNDevices();
        for (int j = 0; j < nDevs; j++) {
            Ptr<LteEnbNetDevice> enbdev = node->GetDevice(j)->GetObject<LteEnbNetDevice>();
            Ptr<MmWaveEnbNetDevice> mmdev = node->GetDevice(j)->GetObject<MmWaveEnbNetDevice>();
            if (enbdev) {
                Vector pos = node->GetObject<MobilityModel>()->GetPosition();
                std::ofstream outFile1;
                outFile1.open(filename1.c_str(), std::ios_base::out | std::ios_base::app);
                if (!outFile1.is_open()) { NS_LOG_ERROR("Can't open file " << filename1); return; }
                outFile1 << timestamp << "," << enbdev->GetCellId() << "," << pos.x << "," << pos.y
                         << "," << m_startTime << "," << "0" << "," << "30" << std::endl;
                outFile1.close();
            } else if (mmdev) {
                Vector pos = node->GetObject<MobilityModel>()->GetPosition();
                std::ofstream outFile2;
                outFile2.open(filename2.c_str(), std::ios_base::out | std::ios_base::app);
                if (!outFile2.is_open()) { NS_LOG_ERROR("Can't open file " << filename2); return; }
                auto ueMap = mmdev->GetUeMap();
                Ptr<MmWaveEnbPhy> enbPhy = node->GetDevice(j)->GetObject<MmWaveEnbNetDevice>()->GetPhy();
                for (const auto& ue : ueMap) {
                    uint64_t imsi_assoc = ue.second->GetImsi();
                    ue_assoc_list[imsi_assoc - 1] = mmdev->GetCellId();
                }
                uint16_t cell_id = mmdev->GetCellId();
                double es_power = enbPhy->GetTxPower();
                esON_list[cell_id] = (es_power == 0);
                curr_total_energy_consumption += current_energy_consumption[cell_id];
                outFile2 << timestamp << "," << cell_id << "," << pos.x << "," << pos.y << ","
                         << m_startTime << "," << esON_list[cell_id] << ","
                         << current_energy_consumption[cell_id] << "," << max_energy_consumption
                         << "," << sum_curr_total_energy_consumption << std::endl;
                outFile2.close();
            }
        }
    }
    if (mmnode_iterator == num_of_mmdev) sum_curr_total_energy_consumption = curr_total_energy_consumption;
    if (mmnode_iterator == num_of_mmdev && max_energy_consumption < curr_total_energy_consumption)
        max_energy_consumption = curr_total_energy_consumption;
}

void
ClearFile(std::string Filename, uint64_t m_startTime)
{
    std::ofstream outFile;
    outFile.open(Filename.c_str(), std::ios_base::out | std::ios_base::trunc);
    if (!outFile.is_open()) { NS_LOG_ERROR("Can't open file " << Filename); return; }
    outFile.close();
    uint64_t timestamp = m_startTime + (uint64_t)Simulator::Now().GetMilliSeconds();
    std::ofstream outFile1;
    outFile1.open(Filename.c_str(), std::ios_base::out | std::ios_base::app);
    if (Filename == "ue_position.txt") {
        outFile1 << "timestamp,id,x,y,type,cell,simid" << std::endl;
    } else {
        outFile1 << "timestamp,id,x,y,simid,ESstate,currEC,maxEC,totalcurrEC" << std::endl;
        outFile1 << timestamp << "," << "0" << "," << maxXAxis << "," << maxYAxis << std::endl;
    }
    outFile1.close();
}

void
PrintPosition(Ptr<Node> node, int iterator, std::string Filename, uint64_t m_startTime)
{
    uint64_t timestamp = m_startTime + (uint64_t)Simulator::Now().GetMilliSeconds();
    int imsi;
    Ptr<Node> node1 = NodeList::GetNode(iterator);
    int nDevs = node->GetNDevices();
    std::ofstream outFile;
    for (int j = 0; j < nDevs; j++) {
        Ptr<McUeNetDevice> mcuedev = node1->GetDevice(j)->GetObject<McUeNetDevice>();
        Ptr<LteUeNetDevice> uedev = node->GetDevice(j)->GetObject<LteUeNetDevice>();
        Ptr<MmWaveUeNetDevice> mmuedev = node->GetDevice(j)->GetObject<MmWaveUeNetDevice>();
        if (mcuedev) {
            imsi = int(mcuedev->GetImsi());
            int serving_cell = ue_assoc_list[imsi - 1];
            if (serving_cell == 0) serving_cell = 1;
            Ptr<MobilityModel> model = node->GetObject<MobilityModel>();
            Vector position = model->GetPosition();
            NS_LOG_UNCOND("Position of UE with IMSI " << imsi << " is " << model->GetPosition()
                          << " at time " << Simulator::Now().GetSeconds()
                          << ", UE connected to Cell: " << serving_cell);
            outFile.open(Filename.c_str(), std::ios_base::out | std::ios_base::app);
            if (!outFile.is_open()) { NS_LOG_ERROR("Can't open file " << Filename); return; }
            outFile << timestamp << "," << imsi << "," << position.x << "," << position.y << ",mc,"
                    << serving_cell << "," << m_startTime << std::endl;
            outFile.close();
        }
    }
}

void
EnergyConsumptionUpdate(int nodeIndex, std::string filename, double totaloldEnergyConsumption,
                        double totalnewEnergyConsumption)
{
    Time currentTime = Simulator::Now();
    std::ofstream outFile;
    outFile.open(filename, std::ios_base::out | std::ios_base::app);
    outFile << currentTime.GetSeconds() << "," << totalnewEnergyConsumption << ","
            << (totalnewEnergyConsumption - totaloldEnergyConsumption) << std::endl;
    totalnewEnergyConsumption_storage[nodeIndex] = totalnewEnergyConsumption;
}

void
EnergyConsumptionPrint(int nodeIndex)
{
    NS_LOG_UNCOND("Total energy consumption for mmWave cell "
                  << nodeIndex + 2 << ": " << totalnewEnergyConsumption_storage[nodeIndex] << "J"
                  << " at time " << Simulator::Now().GetSeconds()
                  << ", diff from last measurement is: "
                  << (totalnewEnergyConsumption_storage[nodeIndex] -
                      totaloldEnergyConsumption_storage[nodeIndex]) << "J");
    current_energy_consumption[nodeIndex] =
        totalnewEnergyConsumption_storage[nodeIndex] - totaloldEnergyConsumption_storage[nodeIndex];
    totaloldEnergyConsumption_storage[nodeIndex] = totalnewEnergyConsumption_storage[nodeIndex];
}
// ─────────────────────────────────────────────────────────────────────────────

// ── Original GlobalValues (UNCHANGED) ────────────────────────────────────────
static ns3::GlobalValue g_bufferSize("bufferSize", "RLC tx buffer size (MB)",
    ns3::UintegerValue(10), ns3::MakeUintegerChecker<uint32_t>());
static ns3::GlobalValue g_enableTraces("enableTraces", "If true, generate ns-3 traces",
    ns3::BooleanValue(true), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_e2lteEnabled("e2lteEnabled", "If true, send LTE E2 reports",
    ns3::BooleanValue(true), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_e2nrEnabled("e2nrEnabled", "If true, send NR E2 reports",
    ns3::BooleanValue(true), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_e2du("e2du", "If true, send DU reports",
    ns3::BooleanValue(true), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_e2cuUp("e2cuUp", "If true, send CU-UP reports",
    ns3::BooleanValue(true), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_e2cuCp("e2cuCp", "If true, send CU-CP reports",
    ns3::BooleanValue(true), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_reducedPmValues("reducedPmValues",
    "If true, use a subset of the pm containers", ns3::BooleanValue(false), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_hoSinrDifference("hoSinrDifference",
    "HO threshold between MmWave eNBs", ns3::DoubleValue(3), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_indicationPeriodicity("indicationPeriodicity",
    "E2 Indication Periodicity (seconds)", ns3::DoubleValue(0.1),
    ns3::MakeDoubleChecker<double>(0.01, 2.0));
static ns3::GlobalValue g_simTime("simTime", "Simulation time in seconds",
    ns3::DoubleValue(80), ns3::MakeDoubleChecker<double>(0.1, 100000.0));
static ns3::GlobalValue g_outageThreshold("outageThreshold", "SNR threshold for outage [dB]",
    ns3::DoubleValue(-5.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_numberOfRaPreambles("numberOfRaPreambles",
    "RACH preambles for contention", ns3::UintegerValue(40), ns3::MakeUintegerChecker<uint8_t>());
static ns3::GlobalValue g_handoverMode("handoverMode",
    "HO heuristic: NoAuto|FixedTtt|DynamicTtt|Threshold",
    ns3::StringValue("DynamicTtt"), ns3::MakeStringChecker());
static ns3::GlobalValue g_e2TermIp("e2TermIp", "IP of RIC E2 termination",
    ns3::StringValue("127.0.0.1"), ns3::MakeStringChecker());
static ns3::GlobalValue g_enableE2FileLogging("enableE2FileLogging",
    "If true, generate offline file logging instead of connecting to RIC",
    ns3::BooleanValue(false), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_e2_func_id("KPM_E2functionID", "Function ID to subscribe",
    ns3::DoubleValue(2), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_rc_e2_func_id("RC_E2functionID", "Function ID to subscribe",
    ns3::DoubleValue(3), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_controlFileName("controlFileName",
    "Path to the control file", ns3::StringValue(""), ns3::MakeStringChecker());
static ns3::GlobalValue mmWave_nodes("N_MmWaveEnbNodes", "Number of mmWave gNBs",
    ns3::UintegerValue(4), ns3::MakeUintegerChecker<uint8_t>());
static ns3::GlobalValue ue_s("N_Ues", "Number of UEs",
    ns3::UintegerValue(15), ns3::MakeUintegerChecker<uint32_t>());
static ns3::GlobalValue center_freq("CenterFrequency", "Center Frequency [Hz]",
    ns3::DoubleValue(3.5e9), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue bandwidth_value("Bandwidth", "Bandwidth [Hz]",
    ns3::DoubleValue(20e6), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue interside_distance_value_ue("IntersideDistanceUEs",
    "UE spread radius [m]", ns3::DoubleValue(400), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue interside_distance_value_cell("IntersideDistanceCells",
    "gNB inter-site distance [m]", ns3::DoubleValue(200), ns3::MakeDoubleChecker<double>());
// ─────────────────────────────────────────────────────────────────────────────

// ── JAMMER GlobalValues (ADDED — paper Section IV) ───────────────────────────
// Jammer type codes [R6, R7]:
//   0=BARRAGE  1=PARTIAL_BAND  2=PULSE  3=SWEEP  4=REACTIVE  5=DECEPTIVE  6=MULTI_TONE
static ns3::GlobalValue g_jammerEnabled("JammerEnabled",
    "If true, inject jammers into the SpectrumChannel",
    ns3::BooleanValue(false), ns3::MakeBooleanChecker());
static ns3::GlobalValue g_nJammers("N_Jammers",
    "Number of simultaneous jammers (0-4) [R6]",
    ns3::UintegerValue(0), ns3::MakeUintegerChecker<uint32_t>());
// Jammer 0
static ns3::GlobalValue g_j0type("Jammer0Type", "Jammer 0 type code (0-6)",
    ns3::IntegerValue(0), ns3::MakeIntegerChecker<int>());
static ns3::GlobalValue g_j0x("Jammer0X", "Jammer 0 X position [m]",
    ns3::DoubleValue(424.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j0y("Jammer0Y", "Jammer 0 Y position [m]",
    ns3::DoubleValue(326.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j0power("Jammer0PowerDbm", "Jammer 0 TX power [dBm]",
    ns3::DoubleValue(30.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j0start("Jammer0Start", "Jammer 0 start time [s]",
    ns3::DoubleValue(10.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j0stop("Jammer0Stop", "Jammer 0 stop time [s]",
    ns3::DoubleValue(70.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j0partialRatio("Jammer0PartialRatio",
    "Fraction of BW for partial-band jammer [0-1]",
    ns3::DoubleValue(0.5), ns3::MakeDoubleChecker<double>(0.01, 1.0));
static ns3::GlobalValue g_j0dutyCycle("Jammer0DutyCycle",
    "Duty cycle for pulse jammer [0-1]",
    ns3::DoubleValue(0.5), ns3::MakeDoubleChecker<double>(0.01, 1.0));
// Jammer 1
static ns3::GlobalValue g_j1type("Jammer1Type", "Jammer 1 type code (0-6)",
    ns3::IntegerValue(0), ns3::MakeIntegerChecker<int>());
static ns3::GlobalValue g_j1x("Jammer1X", "Jammer 1 X position [m]",
    ns3::DoubleValue(410.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j1y("Jammer1Y", "Jammer 1 Y position [m]",
    ns3::DoubleValue(330.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j1power("Jammer1PowerDbm", "Jammer 1 TX power [dBm]",
    ns3::DoubleValue(25.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j1start("Jammer1Start", "Jammer 1 start time [s]",
    ns3::DoubleValue(15.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j1stop("Jammer1Stop", "Jammer 1 stop time [s]",
    ns3::DoubleValue(70.0), ns3::MakeDoubleChecker<double>());
// Jammer 2
static ns3::GlobalValue g_j2type("Jammer2Type", "Jammer 2 type code (0-6)",
    ns3::IntegerValue(2), ns3::MakeIntegerChecker<int>());
static ns3::GlobalValue g_j2x("Jammer2X", "Jammer 2 X position [m]",
    ns3::DoubleValue(650.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j2y("Jammer2Y", "Jammer 2 Y position [m]",
    ns3::DoubleValue(450.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j2power("Jammer2PowerDbm", "Jammer 2 TX power [dBm]",
    ns3::DoubleValue(20.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j2start("Jammer2Start", "Jammer 2 start time [s]",
    ns3::DoubleValue(20.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j2stop("Jammer2Stop", "Jammer 2 stop time [s]",
    ns3::DoubleValue(60.0), ns3::MakeDoubleChecker<double>());
// Jammer 3
static ns3::GlobalValue g_j3type("Jammer3Type", "Jammer 3 type code (0-6)",
    ns3::IntegerValue(4), ns3::MakeIntegerChecker<int>());
static ns3::GlobalValue g_j3x("Jammer3X", "Jammer 3 X position [m]",
    ns3::DoubleValue(500.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j3y("Jammer3Y", "Jammer 3 Y position [m]",
    ns3::DoubleValue(673.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j3power("Jammer3PowerDbm", "Jammer 3 TX power [dBm]",
    ns3::DoubleValue(18.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j3start("Jammer3Start", "Jammer 3 start time [s]",
    ns3::DoubleValue(25.0), ns3::MakeDoubleChecker<double>());
static ns3::GlobalValue g_j3stop("Jammer3Stop", "Jammer 3 stop time [s]",
    ns3::DoubleValue(55.0), ns3::MakeDoubleChecker<double>());
// ─────────────────────────────────────────────────────────────────────────────

// ── NEW: Write gNB positions CSV (needed by Python xApp localizer) ────────────
static void
WriteGnbPositionsCsv(const NodeContainer& lteNodes, const NodeContainer& mmWaveNodes,
                     const std::string& filename)
{
    std::ofstream f(filename);
    if (!f.is_open()) { NS_LOG_ERROR("Cannot open " << filename); return; }
    f << "cell_id,type,x,y,z\n";
    for (uint32_t i = 0; i < lteNodes.GetN(); i++) {
        Vector pos = lteNodes.Get(i)->GetObject<MobilityModel>()->GetPosition();
        Ptr<LteEnbNetDevice> d = lteNodes.Get(i)->GetDevice(0)->GetObject<LteEnbNetDevice>();
        uint16_t cid = d ? d->GetCellId() : (uint16_t)(i + 1);
        f << cid << ",LTE," << pos.x << "," << pos.y << "," << pos.z << "\n";
    }
    for (uint32_t i = 0; i < mmWaveNodes.GetN(); i++) {
        Vector pos = mmWaveNodes.Get(i)->GetObject<MobilityModel>()->GetPosition();
        Ptr<MmWaveEnbNetDevice> d = mmWaveNodes.Get(i)->GetDevice(0)->GetObject<MmWaveEnbNetDevice>();
        uint16_t cid = d ? d->GetCellId() : (uint16_t)(i + 2);
        f << cid << ",mmWave," << pos.x << "," << pos.y << "," << pos.z << "\n";
    }
    f.close();
    NS_LOG_UNCOND("[Jammer] gNB positions CSV written: " << filename);
}

// ── NEW: Write jammer ground-truth CSV ───────────────────────────────────────
static void
WriteJammerGroundTruthCsv(const std::vector<JammerConfig>& configs,
                           const std::string& filename)
{
    std::ofstream f(filename);
    if (!f.is_open()) { NS_LOG_ERROR("Cannot open " << filename); return; }
    f << "jammer_id,type_code,type_name,x,y,z,power_dbm,start_s,stop_s,bw_hz,partial_ratio,duty_cycle\n";
    const char* typeNames[] = {"BARRAGE","PARTIAL_BAND","PULSE","SWEEP","REACTIVE","DECEPTIVE","MULTI_TONE"};
    for (size_t i = 0; i < configs.size(); i++) {
        const JammerConfig& c = configs[i];
        std::string tname = (c.type >= 0 && c.type <= 6) ? typeNames[c.type] : "UNKNOWN";
        f << i << "," << c.type << "," << tname << ","
          << c.x << "," << c.y << "," << c.z << ","
          << c.powerDbm << "," << c.startTime << "," << c.stopTime << ","
          << c.bandwidthHz << "," << c.partialRatio << "," << c.dutyCycle << "\n";
    }
    f.close();
    NS_LOG_UNCOND("[Jammer] Ground-truth CSV written: " << filename);
}
// ─────────────────────────────────────────────────────────────────────────────

int
main(int argc, char* argv[])
{
    maxXAxis = 4000;
    maxYAxis = 4000;

    CommandLine cmd;
    // Jammer args -- use without --ns3:: prefix
    bool     jammerEnabledCL = false;
    uint32_t nJammersCL = 0;
    int    j0type=0,j1type=0,j2type=2,j3type=4;
    double j0x=424,j0y=326,j0pwr=30,j0start=10,j0stop=70,j0pr=0.5,j0dc=0.5;
    double j1x=410,j1y=330,j1pwr=25,j1start=15,j1stop=70;
    double j2x=650,j2y=450,j2pwr=20,j2start=20,j2stop=60;
    double j3x=500,j3y=673,j3pwr=18,j3start=25,j3stop=55;
    cmd.AddValue("JammerEnabled",     "Enable jammer",         jammerEnabledCL);
    cmd.AddValue("N_Jammers",         "Number of jammers 0-4", nJammersCL);
    cmd.AddValue("Jammer0Type",       "J0 type 0-6",           j0type);
    cmd.AddValue("Jammer0X",          "J0 X [m]",              j0x);
    cmd.AddValue("Jammer0Y",          "J0 Y [m]",              j0y);
    cmd.AddValue("Jammer0PowerDbm",   "J0 power [dBm]",        j0pwr);
    cmd.AddValue("Jammer0Start",      "J0 start [s]",          j0start);
    cmd.AddValue("Jammer0Stop",       "J0 stop [s]",           j0stop);
    cmd.AddValue("Jammer0PartialRatio","J0 partial BW frac",   j0pr);
    cmd.AddValue("Jammer0DutyCycle",  "J0 duty cycle",         j0dc);
    cmd.AddValue("Jammer1Type",       "J1 type",               j1type);
    cmd.AddValue("Jammer1X",          "J1 X [m]",              j1x);
    cmd.AddValue("Jammer1Y",          "J1 Y [m]",              j1y);
    cmd.AddValue("Jammer1PowerDbm",   "J1 power [dBm]",        j1pwr);
    cmd.AddValue("Jammer1Start",      "J1 start [s]",          j1start);
    cmd.AddValue("Jammer1Stop",       "J1 stop [s]",           j1stop);
    cmd.AddValue("Jammer2Type",       "J2 type",               j2type);
    cmd.AddValue("Jammer2X",          "J2 X [m]",              j2x);
    cmd.AddValue("Jammer2Y",          "J2 Y [m]",              j2y);
    cmd.AddValue("Jammer2PowerDbm",   "J2 power [dBm]",        j2pwr);
    cmd.AddValue("Jammer2Start",      "J2 start [s]",          j2start);
    cmd.AddValue("Jammer2Stop",       "J2 stop [s]",           j2stop);
    cmd.AddValue("Jammer3Type",       "J3 type",               j3type);
    cmd.AddValue("Jammer3X",          "J3 X [m]",              j3x);
    cmd.AddValue("Jammer3Y",          "J3 Y [m]",              j3y);
    cmd.AddValue("Jammer3PowerDbm",   "J3 power [dBm]",        j3pwr);
    cmd.AddValue("Jammer3Start",      "J3 start [s]",          j3start);
    cmd.AddValue("Jammer3Stop",       "J3 stop [s]",           j3stop);
    cmd.Parse(argc, argv);

    bool harqEnabled = true;

    UintegerValue uintegerValue;
    BooleanValue  booleanValue;
    StringValue   stringValue;
    DoubleValue   doubleValue;
    IntegerValue  integerValue;

    // ── Read original GlobalValues (UNCHANGED) ────────────────────────────────
    GlobalValue::GetValueByName("hoSinrDifference", doubleValue);
    double hoSinrDifference = doubleValue.Get();
    GlobalValue::GetValueByName("bufferSize", uintegerValue);
    uint32_t bufferSize = uintegerValue.Get();
    GlobalValue::GetValueByName("enableTraces", booleanValue);
    bool enableTraces = booleanValue.Get();
    GlobalValue::GetValueByName("outageThreshold", doubleValue);
    double outageThreshold = doubleValue.Get();
    GlobalValue::GetValueByName("handoverMode", stringValue);
    std::string handoverMode = stringValue.Get();
    GlobalValue::GetValueByName("e2TermIp", stringValue);
    std::string e2TermIp = stringValue.Get();
    GlobalValue::GetValueByName("enableE2FileLogging", booleanValue);
    bool enableE2FileLogging = booleanValue.Get();
    GlobalValue::GetValueByName("KPM_E2functionID", doubleValue);
    double kpm_e2_func_id = doubleValue.Get();
    GlobalValue::GetValueByName("RC_E2functionID", doubleValue);
    double rc_e2_func_id = doubleValue.Get();
    GlobalValue::GetValueByName("numberOfRaPreambles", uintegerValue);
    uint8_t numberOfRaPreambles = uintegerValue.Get();
    GlobalValue::GetValueByName("e2lteEnabled", booleanValue);
    bool e2lteEnabled = booleanValue.Get();
    GlobalValue::GetValueByName("e2nrEnabled", booleanValue);
    bool e2nrEnabled = booleanValue.Get();
    GlobalValue::GetValueByName("e2du", booleanValue);
    bool e2du = booleanValue.Get();
    GlobalValue::GetValueByName("e2cuUp", booleanValue);
    bool e2cuUp = booleanValue.Get();
    GlobalValue::GetValueByName("e2cuCp", booleanValue);
    bool e2cuCp = booleanValue.Get();
    GlobalValue::GetValueByName("reducedPmValues", booleanValue);
    bool reducedPmValues = booleanValue.Get();
    GlobalValue::GetValueByName("indicationPeriodicity", doubleValue);
    double indicationPeriodicity = doubleValue.Get();
    GlobalValue::GetValueByName("controlFileName", stringValue);
    std::string controlFilename = stringValue.Get();
    GlobalValue::GetValueByName("Bandwidth", doubleValue);
    double bandwidth = doubleValue.Get();
    GlobalValue::GetValueByName("CenterFrequency", doubleValue);
    double centerFrequency = doubleValue.Get();
    GlobalValue::GetValueByName("IntersideDistanceUEs", doubleValue);
    double isd_ue = doubleValue.Get();
    GlobalValue::GetValueByName("IntersideDistanceCells", doubleValue);
    double isd_cell = doubleValue.Get();
    int numAntennasMcUe = 1;
    int numAntennasMmWave = 1;
    GlobalValue::GetValueByName("N_MmWaveEnbNodes", uintegerValue);
    uint8_t nMmWaveEnbNodes = uintegerValue.Get();
    uint8_t nLteEnbNodes = 1;
    GlobalValue::GetValueByName("N_Ues", uintegerValue);
    uint32_t ues = uintegerValue.Get();
    uint8_t nUeNodes = (uint8_t)ues;
    GlobalValue::GetValueByName("simTime", doubleValue);
    double simTime = doubleValue.Get();

    NS_LOG_UNCOND("bufferSize=" << bufferSize << " outageThreshold=" << outageThreshold
                  << " handoverMode=" << handoverMode << " e2TermIp=" << e2TermIp
                  << " enableE2FileLogging=" << enableE2FileLogging
                  << " KPM_FuncID=" << kpm_e2_func_id
                  << " simTime=" << simTime << "s");

        // Jammer params read from CommandLine (cmd.AddValue above)
    bool jammerEnabled = jammerEnabledCL;
    uint32_t nJammers  = nJammersCL;

    // Build jammer config list from CommandLine variables
    int    jtypes[4]  = {j0type,  j1type,  j2type,  j3type};
    double jxarr[4]   = {j0x,     j1x,     j2x,     j3x};
    double jyarr[4]   = {j0y,     j1y,     j2y,     j3y};
    double jpwr[4]    = {j0pwr,   j1pwr,   j2pwr,   j3pwr};
    double jstart[4]  = {j0start, j1start, j2start, j3start};
    double jstop_[4]  = {j0stop,  j1stop,  j2stop,  j3stop};
    std::vector<JammerConfig> jammerConfigs;
    if (jammerEnabled && nJammers > 0) {
        for (uint32_t ji = 0; ji < std::min(nJammers, (uint32_t)4); ji++) {
            JammerConfig cfg;
            cfg.type         = jtypes[ji];
            cfg.x            = jxarr[ji];
            cfg.y            = jyarr[ji];
            cfg.z            = 1.5;
            cfg.powerDbm     = jpwr[ji];
            cfg.startTime    = jstart[ji];
            cfg.stopTime     = jstop_[ji];
            cfg.bandwidthHz  = bandwidth;
            cfg.partialRatio = (ji == 0) ? j0pr : 0.5;
            cfg.dutyCycle    = (ji == 0) ? j0dc : 0.5;
            jammerConfigs.push_back(cfg);
            NS_LOG_UNCOND("[Jammer] Config J" << ji
                << ": type=" << cfg.type << " pos=(" << cfg.x << "," << cfg.y << ")"
                << " pwr=" << cfg.powerDbm << "dBm"
                << " t=[" << cfg.startTime << "," << cfg.stopTime << "]s");
        }
    }
    // ─────────────────────────────────────────────────────────────────────────

    // ── Original ns-3 configuration (UNCHANGED) ───────────────────────────────
    Config::SetDefault("ns3::LteEnbNetDevice::ControlFileName", StringValue(controlFilename));
    Config::SetDefault("ns3::LteEnbNetDevice::E2Periodicity", DoubleValue(indicationPeriodicity));
    Config::SetDefault("ns3::MmWaveEnbNetDevice::E2Periodicity", DoubleValue(indicationPeriodicity));
    Config::SetDefault("ns3::MmWaveHelper::E2ModeLte", BooleanValue(e2lteEnabled));
    Config::SetDefault("ns3::MmWaveHelper::E2ModeNr", BooleanValue(e2nrEnabled));
    Config::SetDefault("ns3::MmWaveEnbNetDevice::EnableDuReport", BooleanValue(e2du));
    Config::SetDefault("ns3::MmWaveEnbNetDevice::EnableCuUpReport", BooleanValue(e2cuUp));
    Config::SetDefault("ns3::LteEnbNetDevice::EnableCuUpReport", BooleanValue(e2cuUp));
    Config::SetDefault("ns3::MmWaveEnbNetDevice::EnableCuCpReport", BooleanValue(e2cuCp));
    Config::SetDefault("ns3::LteEnbNetDevice::EnableCuCpReport", BooleanValue(e2cuCp));
    Config::SetDefault("ns3::MmWaveEnbNetDevice::ReducedPmValues", BooleanValue(reducedPmValues));
    Config::SetDefault("ns3::LteEnbNetDevice::ReducedPmValues", BooleanValue(reducedPmValues));
    Config::SetDefault("ns3::LteEnbNetDevice::EnableE2FileLogging", BooleanValue(enableE2FileLogging));
    Config::SetDefault("ns3::MmWaveEnbNetDevice::EnableE2FileLogging", BooleanValue(enableE2FileLogging));
    Config::SetDefault("ns3::LteEnbNetDevice::KPM_E2functionID", DoubleValue(kpm_e2_func_id));
    Config::SetDefault("ns3::MmWaveEnbNetDevice::KPM_E2functionID", DoubleValue(kpm_e2_func_id));
    Config::SetDefault("ns3::LteEnbNetDevice::RC_E2functionID", DoubleValue(rc_e2_func_id));
    Config::SetDefault("ns3::MmWaveEnbMac::NumberOfRaPreambles", UintegerValue(numberOfRaPreambles));
    Config::SetDefault("ns3::MmWaveHelper::HarqEnabled", BooleanValue(harqEnabled));
    Config::SetDefault("ns3::MmWaveHelper::UseIdealRrc", BooleanValue(true));
    Config::SetDefault("ns3::MmWaveHelper::E2TermIp", StringValue(e2TermIp));
    Config::SetDefault("ns3::MmWaveFlexTtiMacScheduler::HarqEnabled", BooleanValue(harqEnabled));
    Config::SetDefault("ns3::MmWavePhyMacCommon::NumHarqProcess", UintegerValue(100));

    // ── Path-loss model (UNCHANGED — 3GPP TR 38.901 UMi-StreetCanyon [R9]) ───
    Config::SetDefault("ns3::PhasedArrayModel::AntennaElement",
        PointerValue(CreateObject<IsotropicAntennaModel>()));
    Config::SetDefault("ns3::ThreeGppChannelModel::UpdatePeriod", TimeValue(MilliSeconds(100.0)));
    Config::SetDefault("ns3::ThreeGppChannelConditionModel::UpdatePeriod", TimeValue(MilliSeconds(100)));
    Config::SetDefault("ns3::LteRlcAm::ReportBufferStatusTimer", TimeValue(MilliSeconds(10.0)));
    Config::SetDefault("ns3::LteRlcUmLowLat::ReportBufferStatusTimer", TimeValue(MilliSeconds(10.0)));
    Config::SetDefault("ns3::LteRlcUm::MaxTxBufferSize", UintegerValue(bufferSize * 1024 * 1024));
    Config::SetDefault("ns3::LteRlcUmLowLat::MaxTxBufferSize", UintegerValue(bufferSize * 1024 * 1024));
    Config::SetDefault("ns3::LteRlcAm::MaxTxBufferSize", UintegerValue(bufferSize * 1024 * 1024));
    Config::SetDefault("ns3::LteEnbRrc::OutageThreshold", DoubleValue(outageThreshold));
    Config::SetDefault("ns3::LteEnbRrc::SecondaryCellHandoverMode", StringValue(handoverMode));
    Config::SetDefault("ns3::LteEnbRrc::HoSinrDifference", DoubleValue(hoSinrDifference));
    Config::SetDefault("ns3::ThreeGppPropagationLossModel::Frequency", DoubleValue(3.5e9));
    Config::SetDefault("ns3::ThreeGppPropagationLossModel::ShadowingEnabled", BooleanValue(false));

    Config::SetDefault("ns3::McUeNetDevice::AntennaNum", UintegerValue(numAntennasMcUe));
    Config::SetDefault("ns3::MmWaveNetDevice::AntennaNum", UintegerValue(numAntennasMmWave));
    Config::SetDefault("ns3::MmWavePhyMacCommon::Bandwidth", DoubleValue(bandwidth));
    Config::SetDefault("ns3::MmWavePhyMacCommon::CenterFreq", DoubleValue(centerFrequency));

    // ── mmWave Helper (UNCHANGED — path-loss model preserved) ────────────────
    Ptr<MmWaveHelper> mmwaveHelper = CreateObject<MmWaveHelper>();
    mmwaveHelper->SetPathlossModelType("ns3::ThreeGppUmiStreetCanyonPropagationLossModel");
    mmwaveHelper->SetChannelConditionModelType("ns3::ThreeGppUmiStreetCanyonChannelConditionModel");

    Ptr<MmWavePointToPointEpcHelper> epcHelper = CreateObject<MmWavePointToPointEpcHelper>();
    mmwaveHelper->SetEpcHelper(epcHelper);

    // ── Network topology (UNCHANGED) ─────────────────────────────────────────
    NodeContainer ueNodes;
    NodeContainer mmWaveEnbNodes;
    NodeContainer lteEnbNodes;
    NodeContainer allEnbNodes;
    mmWaveEnbNodes.Create(nMmWaveEnbNodes);
    lteEnbNodes.Create(nLteEnbNodes);
    ueNodes.Create(nUeNodes);
    allEnbNodes.Add(lteEnbNodes);
    allEnbNodes.Add(mmWaveEnbNodes);

    NodeContainerManager::GetInstance().SetMmWaveEnbNodes(mmWaveEnbNodes);

    Vector centerPosition = Vector(maxXAxis / 2, maxYAxis / 2, 3);

    Ptr<ListPositionAllocator> enbPositionAlloc = CreateObject<ListPositionAllocator>();
    enbPositionAlloc->Add(centerPosition);
    enbPositionAlloc->Add(centerPosition);
    double nConstellation = nMmWaveEnbNodes - 1;
    for (int8_t i = 0; i < (int8_t)nConstellation; ++i) {
        double xc = isd_cell * cos((2 * M_PI * i) / nConstellation);
        double yc = isd_cell * sin((2 * M_PI * i) / nConstellation);
        enbPositionAlloc->Add(Vector(centerPosition.x + xc, centerPosition.y + yc, 3));
    }

    MobilityHelper enbmobility;
    enbmobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    enbmobility.SetPositionAllocator(enbPositionAlloc);
    enbmobility.Install(allEnbNodes);

    // ── UE mobility (UNCHANGED) ──────────────────────────────────────────────
    MobilityHelper uemobility;
    Ptr<UniformDiscPositionAllocator> uePositionAlloc = CreateObject<UniformDiscPositionAllocator>();
    uePositionAlloc->SetX(centerPosition.x);
    uePositionAlloc->SetY(centerPosition.y);
    uePositionAlloc->SetRho(isd_ue);
    Ptr<UniformRandomVariable> speed = CreateObject<UniformRandomVariable>();
    speed->SetAttribute("Min", DoubleValue(2.0));
    speed->SetAttribute("Max", DoubleValue(4.0));
    uemobility.SetMobilityModel("ns3::RandomWalk2dOutdoorMobilityModel",
        "Speed", PointerValue(speed),
        "Bounds", RectangleValue(Rectangle(0, maxXAxis, 0, maxYAxis)));
    uemobility.SetPositionAllocator(uePositionAlloc);
    uemobility.Install(ueNodes);

    // ── Internet and devices (UNCHANGED) ─────────────────────────────────────
    Ptr<Node> pgw = epcHelper->GetPgwNode();
    NodeContainer remoteHostContainer;
    remoteHostContainer.Create(1);
    Ptr<Node> remoteHost = remoteHostContainer.Get(0);
    InternetStackHelper internet;
    internet.Install(remoteHostContainer);
    PointToPointHelper p2ph;
    p2ph.SetDeviceAttribute("DataRate", DataRateValue(DataRate("100Gb/s")));
    p2ph.SetDeviceAttribute("Mtu", UintegerValue(2500));
    p2ph.SetChannelAttribute("Delay", TimeValue(Seconds(0.010)));
    NetDeviceContainer internetDevices = p2ph.Install(pgw, remoteHost);
    Ipv4AddressHelper ipv4h;
    ipv4h.SetBase("1.0.0.0", "255.0.0.0");
    Ipv4InterfaceContainer internetIpIfaces = ipv4h.Assign(internetDevices);
    Ipv4Address remoteHostAddr = internetIpIfaces.GetAddress(1);
    Ipv4StaticRoutingHelper ipv4RoutingHelper;
    Ptr<Ipv4StaticRouting> remoteHostStaticRouting =
        ipv4RoutingHelper.GetStaticRouting(remoteHost->GetObject<Ipv4>());
    remoteHostStaticRouting->AddNetworkRouteTo(Ipv4Address("7.0.0.0"), Ipv4Mask("255.0.0.0"), 1);

    // ── Device installation (UNCHANGED — McUeNetDevice preserved) ────────────
    NetDeviceContainer lteEnbDevs    = mmwaveHelper->InstallLteEnbDevice(lteEnbNodes);
    NetDeviceContainer mmWaveEnbDevs = mmwaveHelper->InstallEnbDevice(mmWaveEnbNodes);
    NetDeviceContainer mcUeDevs      = mmwaveHelper->InstallMcUeDevice(ueNodes);

    internet.Install(ueNodes);
    Ipv4InterfaceContainer ueIpIface = epcHelper->AssignUeIpv4Address(NetDeviceContainer(mcUeDevs));
    for (uint32_t u = 0; u < ueNodes.GetN(); ++u) {
        Ptr<Node> ueNode = ueNodes.Get(u);
        Ptr<Ipv4StaticRouting> ueStaticRouting =
            ipv4RoutingHelper.GetStaticRouting(ueNode->GetObject<Ipv4>());
        ueStaticRouting->SetDefaultRoute(epcHelper->GetUeDefaultGatewayAddress(), 1);
    }
    mmwaveHelper->AddX2Interface(lteEnbNodes, mmWaveEnbNodes);
    mmwaveHelper->AttachToClosestEnb(mcUeDevs, mmWaveEnbDevs, lteEnbDevs);

    // ── Energy model (UNCHANGED) ──────────────────────────────────────────────
    BasicEnergySourceHelper basicEnergySourceHelper;
    basicEnergySourceHelper.Set("BasicEnergySourceInitialEnergyJ", DoubleValue(1000000000000));
    basicEnergySourceHelper.Set("BasicEnergySupplyVoltageV", DoubleValue(5.0));
    energy::EnergySourceContainer sources = basicEnergySourceHelper.Install(mmWaveEnbNodes);
    MmWaveRadioEnergyModelEnbHelper nrEnbHelper;
    energy::DeviceEnergyModelContainer deviceEModel = nrEnbHelper.Install(mmWaveEnbDevs, sources);

    int numPrints = (int)(simTime / 0.1);
    std::vector<std::ofstream> outFiles;
    for (int x = 0; x < nMmWaveEnbNodes; ++x) {
        std::ostringstream energyFileName;
        energyFileName << "energyfilecell" << x + 2 << ".csv";
        std::ofstream outFile;
        outFile.open(energyFileName.str(), std::ios_base::out | std::ios_base::trunc);
        outFile << "Time,NetEnergy,DiffEnergy" << std::endl;
        outFiles.push_back(std::move(outFile));
    }
    for (int x = 0; x < nMmWaveEnbNodes; ++x) {
        std::ostringstream filename;
        filename << "energyfilecell" << x + 2 << ".csv";
        deviceEModel.Get(x)->TraceConnectWithoutContext(
            "TotalEnergyConsumption",
            MakeBoundCallback(&EnergyConsumptionUpdate, x, filename.str()));
        for (int i = 0; i < numPrints; i++) {
            Simulator::Schedule(Seconds(i * simTime / numPrints), &EnergyConsumptionPrint, x);
        }
    }

    // ── Applications — UDP DL/UL traffic (UNCHANGED) ─────────────────────────
    uint16_t portUdp = 60000;
    Address sinkLocalAddressUdp(InetSocketAddress(Ipv4Address::GetAny(), portUdp));
    PacketSinkHelper sinkUdp("ns3::UdpSocketFactory", sinkLocalAddressUdp);
    ApplicationContainer sinkUdpApp = sinkUdp.Install(ueNodes);
    sinkUdpApp.Start(Seconds(0.5));
    sinkUdpApp.Stop(Seconds(simTime));

    // DL: remoteHost → UEs at 1400 B/pkt @ 100 pkt/s [paper Section VIII]
    for (uint32_t u = 0; u < ueNodes.GetN(); u++) {
        UdpClientHelper dlClient(ueIpIface.GetAddress(u), portUdp);
        dlClient.SetAttribute("Interval", TimeValue(MilliSeconds(10)));
        dlClient.SetAttribute("MaxPackets", UintegerValue(0xFFFFFFFF));
        dlClient.SetAttribute("PacketSize", UintegerValue(1400));
        ApplicationContainer dlApp = dlClient.Install(remoteHost);
        dlApp.Start(Seconds(0.5));
        dlApp.Stop(Seconds(simTime));
    }

    // UL: UEs → remoteHost at 400 B/pkt @ 25 pkt/s [paper Section VIII]
    uint16_t portUl = 60001;
    PacketSinkHelper sinkUl("ns3::UdpSocketFactory",
        InetSocketAddress(Ipv4Address::GetAny(), portUl));
    ApplicationContainer ulSinkApp = sinkUl.Install(remoteHost);
    ulSinkApp.Start(Seconds(0.5));
    ulSinkApp.Stop(Seconds(simTime));
    for (uint32_t u = 0; u < ueNodes.GetN(); u++) {
        UdpClientHelper ulClient(remoteHostAddr, portUl);
        ulClient.SetAttribute("Interval", TimeValue(MilliSeconds(40)));
        ulClient.SetAttribute("MaxPackets", UintegerValue(0xFFFFFFFF));
        ulClient.SetAttribute("PacketSize", UintegerValue(400));
        ApplicationContainer ulApp = ulClient.Install(ueNodes.Get(u));
        ulApp.Start(Seconds(0.5));
        ulApp.Stop(Seconds(simTime));
    }

    // ── Original position/gNB logging schedules (UNCHANGED) ──────────────────
    struct timeval time_now{};
    gettimeofday(&time_now, nullptr);
    uint64_t m_startTime = (time_now.tv_sec * 1000) + (time_now.tv_usec / 1000);

    Simulator::Schedule(Seconds(0), &ClearFile, "ue_position.txt", m_startTime);
    Simulator::Schedule(Seconds(0), &ClearFile, "gnbs.txt", m_startTime);
    Simulator::Schedule(Seconds(0), &ClearFile, "enbs.txt", m_startTime);

    for (int i = 0; i < numPrints; i++) {
        double t = i * simTime / numPrints;
        Simulator::Schedule(Seconds(t), &PrintGnuplottableEnbListToFile, m_startTime);
        for (uint32_t u = 0; u < ueNodes.GetN(); u++) {
            Simulator::Schedule(Seconds(t), &PrintPosition, ueNodes.Get(u),
                                ueNodes.Get(u)->GetId(), "ue_position.txt", m_startTime);
        }
    }

    if (enableTraces) {
        mmwaveHelper->EnableTraces();
    }

    // ── JAMMER INJECTION (ADDED — paper Section IV) ───────────────────────────
    // Injected AFTER all original network setup, BEFORE Simulator::Run()
    // Does NOT touch UE, gNB, or path-loss objects.
    if (jammerEnabled && !jammerConfigs.empty()) {
        NS_LOG_UNCOND("\n╔══════════════════════════════════════════════════════╗");
        NS_LOG_UNCOND("║  JAMMER INJECTION — " << jammerConfigs.size() << " jammer(s) active");
        for (size_t ji = 0; ji < jammerConfigs.size(); ji++) {
            const JammerConfig& c = jammerConfigs[ji];
            const char* typeNames[] = {"BARRAGE","PARTIAL_BAND","PULSE","SWEEP",
                                       "REACTIVE","DECEPTIVE","MULTI_TONE"};
            std::string tname = (c.type >= 0 && c.type <= 6) ? typeNames[c.type] : "UNKNOWN";
            NS_LOG_UNCOND("║  J" << ji << " type=" << tname
                << " pos=(" << c.x << "," << c.y << ")m"
                << " pwr=" << c.powerDbm << "dBm"
                << " t=[" << c.startTime << "," << c.stopTime << "]s");
        }
        NS_LOG_UNCOND("╚══════════════════════════════════════════════════════╝");

        // Retrieve the DL SpectrumChannel from the first mmWave gNB PHY
        // and inject all jammers into it.
        Ptr<MmWaveEnbNetDevice> firstMmDev =
            mmWaveEnbNodes.Get(0)->GetDevice(0)->GetObject<MmWaveEnbNetDevice>();
        if (firstMmDev) {
            // MmWaveSpectrumPhy has no public GetChannel().
            // If GetDlChannel() also fails: grep -n "GetDl" src/mmwave/helper/mmwave-helper.h
            Ptr<SpectrumChannel> dlChannel = mmwaveHelper->GetChannel (0);
            if (dlChannel) {
                InjectJammers(dlChannel, jammerConfigs);
                NS_LOG_UNCOND("[Jammer] All jammers injected into DL SpectrumChannel.");
            } else {
                NS_LOG_ERROR("[Jammer] DL SpectrumChannel is null — jammers NOT injected.");
            }
        } else {
            NS_LOG_ERROR("[Jammer] Could not retrieve MmWaveEnbNetDevice — jammers NOT injected.");
        }

        // Write ground-truth CSV for xApp localizer
        WriteJammerGroundTruthCsv(jammerConfigs, "jammer_ground_truth.csv");
    } else {
        // Baseline: write empty ground-truth
        std::ofstream f("jammer_ground_truth.csv");
        f << "jammer_id,type_code,type_name,x,y,z,power_dbm,start_s,stop_s,bw_hz,partial_ratio,duty_cycle\n";
        f.close();
        NS_LOG_UNCOND("[Jammer] JammerEnabled=false — baseline run (no jammer).");
    }

    // Write gNB positions CSV for xApp localizer [paper Section VII]
    WriteGnbPositionsCsv(lteEnbNodes, mmWaveEnbNodes, "gnb_positions.csv");
    // ─────────────────────────────────────────────────────────────────────────

    Simulator::Stop(Seconds(simTime + 2.0));
    NS_LOG_UNCOND("[Sim] Running for " << simTime << " seconds...");
    Simulator::Run();
    Simulator::Destroy();
    NS_LOG_UNCOND("[Sim] Done.");
    return 0;
}
