/* jammer.h — O-RAN Jammer Injection Library for ns-O-RAN / mmWave-LENA
 *
 * PhD Research: "Exploiting E2SM-KPM Loopholes for Jammer Detection and
 * Localization in Open RAN Networks"
 *
 * Implements seven physically realistic jammer types [R6, R7] injected
 * directly into the ns-3 DL SpectrumChannel via WaveformGenerator.
 * No modifications to UE, gNB, or path-loss objects.
 *
 * References:
 *   [R6] Lichtman et al., "5G NR Jamming, Spoofing, and Sniffing",
 *        IEEE ICC Workshops, 2018.
 *   [R7] Marojevic et al., "Performance Analysis of a UAV System in the
 *        Presence of Interference", IEEE VTC, 2018.
 *   [R9] 3GPP TR 38.901 v16.1.0 — UMi-StreetCanyon path-loss model.
 *
 * Jammer type codes:
 *   0  BARRAGE      — Continuous wideband CW [R6]
 *   1  PARTIAL_BAND — Flat PSD over partialRatio × BW [R6]
 *   2  PULSE        — Full-band, duty-cycled on/off [R6]
 *   3  SWEEP        — Single RB, time-shifted across BW [R6]
 *   4  REACTIVE     — Full-band, Poisson-gated [R6,R7]
 *   5  DECEPTIVE    — Pilot-spoof comb (every 4th RB) [R6]
 *   6  MULTI_TONE   — N discrete tones [R6,R7]
 *
 * Usage:
 *   Copy jammer.h alongside your scenario .cc in scratch/
 *   #include "jammer.h"
 *   InjectJammers(dlChannel, configs);
 */

#pragma once

#include "ns3/core-module.h"
#include "ns3/spectrum-module.h"
#include "ns3/mobility-module.h"
#include "ns3/antenna-module.h"
#include "ns3/waveform-generator.h"
#include "ns3/waveform-generator-helper.h"
#include "ns3/non-communicating-net-device.h"
#include <vector>
#include <cmath>
#include <random>

using namespace ns3;

// ─────────────────────────────────────────────────────────────────────────────
// JammerConfig — per-jammer configuration struct
// ─────────────────────────────────────────────────────────────────────────────
struct JammerConfig {
    int    type         = 0;       // 0-6: jammer type code
    double x            = 0.0;    // X position [m]
    double y            = 0.0;    // Y position [m]
    double z            = 1.5;    // Z position [m] (pedestrian height)
    double powerDbm     = 30.0;   // Total TX power [dBm]
    double startTime    = 10.0;   // Activation time [s]
    double stopTime     = 70.0;   // Deactivation time [s]
    double bandwidthHz  = 20e6;   // Carrier bandwidth [Hz] — match scenario BW
    double partialRatio = 0.5;    // Fraction of BW for PARTIAL_BAND [0,1]
    double dutyCycle    = 0.5;    // On-fraction for PULSE [0,1]
    int    nTones       = 8;      // Number of tones for MULTI_TONE
    double centerFreqHz = 3.5e9;  // Center frequency [Hz]
};

// ─────────────────────────────────────────────────────────────────────────────
// Internal helpers
// ─────────────────────────────────────────────────────────────────────────────

// Convert dBm to Watts
static double DbmToWatts(double dBm) { return std::pow(10.0, (dBm - 30.0) / 10.0); }

// Build a flat PSD model spanning [fStart, fStop] with total power P_W
static Ptr<SpectrumValue>
MakeFlatPsd(double fCenterHz, double bwHz, double pWatts,
            Ptr<const SpectrumModel> specModel = nullptr)
{
    // Use a 100-subcarrier uniform grid if no model provided
    uint32_t nSc = 100;
    double scBw  = bwHz / nSc;
    double fStart = fCenterHz - bwHz / 2.0;

    Bands bands;
    for (uint32_t i = 0; i < nSc; i++) {
        BandInfo b;
        b.fl = fStart + i * scBw;
        b.fh = b.fl + scBw;
        b.fc = (b.fl + b.fh) / 2.0;
        bands.push_back(b);
    }
    Ptr<SpectrumModel> sm = Create<SpectrumModel>(bands);
    Ptr<SpectrumValue> psd = Create<SpectrumValue>(sm);
    double psd_W_Hz = pWatts / bwHz;
    (*psd) = psd_W_Hz;
    return psd;
}

// Build a partial-band PSD covering [fCenter - ratio*BW/2, fCenter + ratio*BW/2]
static Ptr<SpectrumValue>
MakePartialBandPsd(double fCenterHz, double bwHz, double pWatts, double ratio)
{
    uint32_t nSc = 100;
    double scBw   = bwHz / nSc;
    double fStart = fCenterHz - bwHz / 2.0;
    uint32_t activeStart = (uint32_t)((1.0 - ratio) / 2.0 * nSc);
    uint32_t activeEnd   = nSc - activeStart;

    Bands bands;
    for (uint32_t i = 0; i < nSc; i++) {
        BandInfo b;
        b.fl = fStart + i * scBw;
        b.fh = b.fl + scBw;
        b.fc = (b.fl + b.fh) / 2.0;
        bands.push_back(b);
    }
    Ptr<SpectrumModel> sm = Create<SpectrumModel>(bands);
    Ptr<SpectrumValue> psd = Create<SpectrumValue>(sm);
    double activeBwHz = ratio * bwHz;
    double psd_W_Hz   = pWatts / activeBwHz;
    for (uint32_t i = activeStart; i < activeEnd; i++) {
        (*psd)[i] = psd_W_Hz;
    }
    return psd;
}

// Build a comb PSD (every `step`-th subcarrier) — used for DECEPTIVE jammer
static Ptr<SpectrumValue>
MakeCombPsd(double fCenterHz, double bwHz, double pWatts, uint32_t step)
{
    uint32_t nSc = 100;
    double scBw   = bwHz / nSc;
    double fStart = fCenterHz - bwHz / 2.0;
    Bands bands;
    for (uint32_t i = 0; i < nSc; i++) {
        BandInfo b;
        b.fl = fStart + i * scBw;
        b.fh = b.fl + scBw;
        b.fc = (b.fl + b.fh) / 2.0;
        bands.push_back(b);
    }
    Ptr<SpectrumModel> sm = Create<SpectrumModel>(bands);
    Ptr<SpectrumValue> psd = Create<SpectrumValue>(sm);
    uint32_t nActive = 0;
    for (uint32_t i = 0; i < nSc; i += step) nActive++;
    double psd_W_Hz = pWatts / (nActive * scBw);
    for (uint32_t i = 0; i < nSc; i += step) (*psd)[i] = psd_W_Hz;
    return psd;
}

// Build a multi-tone PSD at N uniformly spaced tones
static Ptr<SpectrumValue>
MakeMultiTonePsd(double fCenterHz, double bwHz, double pWatts, int nTones)
{
    uint32_t nSc  = 100;
    double scBw   = bwHz / nSc;
    double fStart = fCenterHz - bwHz / 2.0;
    Bands bands;
    for (uint32_t i = 0; i < nSc; i++) {
        BandInfo b;
        b.fl = fStart + i * scBw;
        b.fh = b.fl + scBw;
        b.fc = (b.fl + b.fh) / 2.0;
        bands.push_back(b);
    }
    Ptr<SpectrumModel> sm = Create<SpectrumModel>(bands);
    Ptr<SpectrumValue> psd = Create<SpectrumValue>(sm);
    if (nTones <= 0) nTones = 8;
    double pPerTone = pWatts / nTones;
    double step = (double)nSc / nTones;
    for (int t = 0; t < nTones; t++) {
        uint32_t idx = (uint32_t)(t * step) % nSc;
        (*psd)[idx] = pPerTone / scBw;
    }
    return psd;
}

// ─────────────────────────────────────────────────────────────────────────────
// Pulse jammer on/off callbacks — forward declared
// ─────────────────────────────────────────────────────────────────────────────
static void PulseJammerOff(Ptr<WaveformGenerator> gen, double onSec, double offSec,
                            double stopTime);
static void PulseJammerOn(Ptr<WaveformGenerator> gen, double onSec, double offSec,
                           double stopTime);

static void PulseJammerOff(Ptr<WaveformGenerator> gen, double onSec, double offSec,
                            double stopTime)
{
    gen->Stop();
    if (Simulator::Now().GetSeconds() + offSec < stopTime) {
        Simulator::Schedule(Seconds(offSec), &PulseJammerOn, gen, onSec, offSec, stopTime);
    }
}

static void PulseJammerOn(Ptr<WaveformGenerator> gen, double onSec, double offSec,
                           double stopTime)
{
    gen->Start();
    if (Simulator::Now().GetSeconds() + onSec < stopTime) {
        Simulator::Schedule(Seconds(onSec), &PulseJammerOff, gen, onSec, offSec, stopTime);
    } else {
        Simulator::Schedule(Seconds(stopTime - Simulator::Now().GetSeconds()), [gen]() {
            gen->Stop();
        });
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Reactive jammer — Poisson-gated bursts [R6, R7]
// ─────────────────────────────────────────────────────────────────────────────
static void ReactiveJammerSlot(Ptr<WaveformGenerator> gen, double meanOnSec,
                                double meanOffSec, double stopTime);

static void ReactiveJammerSlot(Ptr<WaveformGenerator> gen, double meanOnSec,
                                double meanOffSec, double stopTime)
{
    if (Simulator::Now().GetSeconds() >= stopTime) {
        gen->Stop();
        return;
    }
    Ptr<ExponentialRandomVariable> rv = CreateObject<ExponentialRandomVariable>();
    rv->SetAttribute("Mean", DoubleValue(meanOnSec));
    double onDuration = std::min(rv->GetValue(), stopTime - Simulator::Now().GetSeconds());
    gen->Start();
    Simulator::Schedule(Seconds(onDuration), [gen, meanOnSec, meanOffSec, stopTime]() {
        gen->Stop();
        if (Simulator::Now().GetSeconds() < stopTime) {
            Ptr<ExponentialRandomVariable> rv2 = CreateObject<ExponentialRandomVariable>();
            rv2->SetAttribute("Mean", DoubleValue(meanOffSec));
            double offDuration = std::min(rv2->GetValue(),
                stopTime - Simulator::Now().GetSeconds());
            Simulator::Schedule(Seconds(offDuration), &ReactiveJammerSlot,
                gen, meanOnSec, meanOffSec, stopTime);
        }
    });
}

// ─────────────────────────────────────────────────────────────────────────────
// Sweep jammer — cycles one active RB across the band [R6]
// ─────────────────────────────────────────────────────────────────────────────
static void SweepJammerStep(Ptr<WaveformGenerator> gen, double fCenterHz, double bwHz,
                             double pWatts, uint32_t nSc, uint32_t currentRb,
                             double stepSec, double stopTime)
{
    if (Simulator::Now().GetSeconds() >= stopTime) { gen->Stop(); return; }

    double scBw   = bwHz / nSc;
    double fStart = fCenterHz - bwHz / 2.0;
    Bands bands;
    for (uint32_t i = 0; i < nSc; i++) {
        BandInfo b;
        b.fl = fStart + i * scBw;
        b.fh = b.fl + scBw;
        b.fc = (b.fl + b.fh) / 2.0;
        bands.push_back(b);
    }
    Ptr<SpectrumModel> sm = Create<SpectrumModel>(bands);
    Ptr<SpectrumValue> psd = Create<SpectrumValue>(sm);
    (*psd)[currentRb % nSc] = pWatts / scBw;
    gen->SetTxPowerSpectralDensity(psd);
    gen->Start();
    Simulator::Schedule(Seconds(stepSec), &SweepJammerStep,
        gen, fCenterHz, bwHz, pWatts, nSc, (currentRb + 1) % nSc, stepSec, stopTime);
}

// ─────────────────────────────────────────────────────────────────────────────
// InjectJammers — main factory [paper Section IV]
// Call once after network/device setup, before Simulator::Run().
// ─────────────────────────────────────────────────────────────────────────────
static void
InjectJammers(Ptr<SpectrumChannel> dlChannel,
              const std::vector<JammerConfig>& configs)
{
    NS_ASSERT_MSG(dlChannel != nullptr, "DL SpectrumChannel must not be null");

    for (size_t ji = 0; ji < configs.size(); ji++) {
        const JammerConfig& c = configs[ji];
        double pWatts = DbmToWatts(c.powerDbm);

        // ── Create a fixed-position node for the jammer ───────────────────
        Ptr<Node> jamNode = CreateObject<Node>();
        Ptr<ListPositionAllocator> posAlloc = CreateObject<ListPositionAllocator>();
        posAlloc->Add(Vector(c.x, c.y, c.z));
        MobilityHelper mob;
        mob.SetMobilityModel("ns3::ConstantPositionMobilityModel");
        mob.SetPositionAllocator(posAlloc);
        mob.Install(jamNode);

        // ── Build the PSD for this jammer type ────────────────────────────
        Ptr<SpectrumValue> txPsd;
        switch (c.type) {
            case 0: // BARRAGE — uniform full-band [R6]
                txPsd = MakeFlatPsd(c.centerFreqHz, c.bandwidthHz, pWatts);
                break;
            case 1: // PARTIAL_BAND [R6]
                txPsd = MakePartialBandPsd(c.centerFreqHz, c.bandwidthHz,
                                           pWatts, c.partialRatio);
                break;
            case 2: // PULSE — same PSD as BARRAGE; toggle via callbacks [R6]
                txPsd = MakeFlatPsd(c.centerFreqHz, c.bandwidthHz, pWatts);
                break;
            case 3: // SWEEP — single RB; PSD updated each step [R6]
                txPsd = MakeFlatPsd(c.centerFreqHz, c.bandwidthHz, pWatts);
                break;
            case 4: // REACTIVE — full-band burst; Poisson gated [R6,R7]
                txPsd = MakeFlatPsd(c.centerFreqHz, c.bandwidthHz, pWatts);
                break;
            case 5: // DECEPTIVE — pilot comb every 4th RB [R6]
                txPsd = MakeCombPsd(c.centerFreqHz, c.bandwidthHz, pWatts, 4);
                break;
            case 6: // MULTI_TONE [R6,R7]
                txPsd = MakeMultiTonePsd(c.centerFreqHz, c.bandwidthHz,
                                         pWatts, c.nTones);
                break;
            default:
                std::cerr << "[Jammer " << ji << "] Unknown type " << c.type
                          << " -- falling back to BARRAGE." << std::endl;
                txPsd = MakeFlatPsd(c.centerFreqHz, c.bandwidthHz, pWatts);
                break;
        }

        // ── WaveformGenerator on a NonCommunicatingNetDevice ─────────────
        Ptr<NonCommunicatingNetDevice> jamDev = CreateObject<NonCommunicatingNetDevice>();
        Ptr<WaveformGenerator> wfGen = CreateObject<WaveformGenerator>();
        wfGen->SetDevice(jamDev);
        wfGen->SetMobility(jamNode->GetObject<MobilityModel>());
        wfGen->SetChannel(dlChannel);
        wfGen->SetTxPowerSpectralDensity(txPsd);
        // Period=0 means continuous; actual periodicity controlled by start/stop scheduling
        wfGen->SetPeriod(Seconds(0.0));
        jamDev->SetPhy(wfGen);
        jamNode->AddDevice(jamDev);

        // ── Schedule start/stop (and type-specific callbacks) ────────────
        double start = c.startTime;
        double stop  = c.stopTime;

        switch (c.type) {
            case 0: // BARRAGE — simple start/stop
            case 1: // PARTIAL_BAND — simple start/stop
            case 5: // DECEPTIVE — simple start/stop
            case 6: // MULTI_TONE — simple start/stop
                Simulator::Schedule(Seconds(start), [wfGen]() { wfGen->Start(); });
                Simulator::Schedule(Seconds(stop),  [wfGen]() { wfGen->Stop();  });
                break;

            case 2: { // PULSE — duty-cycled on/off
                double onSec  = c.dutyCycle * 0.1;  // 100 ms slot
                double offSec = (1.0 - c.dutyCycle) * 0.1;
                if (onSec  < 1e-4) onSec  = 1e-4;
                if (offSec < 1e-4) offSec = 1e-4;
                Simulator::Schedule(Seconds(start), &PulseJammerOn,
                    wfGen, onSec, offSec, stop);
                break;
            }

            case 3: { // SWEEP — one RB per step_sec
                double stepSec = c.bandwidthHz / 200e3 * 0.001; // ~1 ms per 200 kHz RB
                if (stepSec < 0.001) stepSec = 0.001;
                Simulator::Schedule(Seconds(start), &SweepJammerStep,
                    wfGen, c.centerFreqHz, c.bandwidthHz, pWatts,
                    100u, 0u, stepSec, stop);
                Simulator::Schedule(Seconds(stop), [wfGen]() { wfGen->Stop(); });
                break;
            }

            case 4: { // REACTIVE — Poisson-gated bursts
                double meanOn  = 0.5;  // seconds
                double meanOff = 0.3;
                Simulator::Schedule(Seconds(start), &ReactiveJammerSlot,
                    wfGen, meanOn, meanOff, stop);
                break;
            }
        }

        NS_LOG_UNCOND("[Jammer " << ji << "] Installed: type=" << c.type
            << " at (" << c.x << "," << c.y << ","  << c.z << ")m"
            << " pwr=" << c.powerDbm << "dBm"
            << " BW=" << c.bandwidthHz / 1e6 << "MHz"
            << " t=[" << start << "," << stop << "]s");
    }
}
