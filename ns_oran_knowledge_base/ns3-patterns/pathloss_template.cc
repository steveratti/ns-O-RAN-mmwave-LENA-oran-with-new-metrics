/**
 * @file pathloss_template.cc
 * @brief C++ template for implementing 3GPP TR 38.901 path loss models in NS-3.
 *
 * This template follows the exact pattern used by NS-3's ThreeGppPropagationLossModel
 * class hierarchy. Use this as a reference when modifying or extending existing models.
 *
 * Reference: knowledge-base/01_channel_models_38901.md
 * Source: src/propagation/model/three-gpp-propagation-loss-model.cc (NS-3)
 *
 * USAGE WITH GEMINI:
 *   Tell Gemini: "Use @knowledge-base/ns3-patterns/pathloss_template.cc as the
 *   implementation pattern when generating path loss modifications."
 */

#include <cmath>
#include <algorithm>

// ============================================================================
// HELPER FUNCTIONS (mirror of NS-3 internal utilities)
// ============================================================================

/**
 * Compute 3D distance from 2D distance and antenna heights.
 * @param d2D  2D horizontal distance [m]
 * @param hBS  BS antenna height [m]
 * @param hUT  UT antenna height [m]
 * @return 3D distance [m]
 */
static double Compute3dDistance(double d2D, double hBS, double hUT)
{
    return std::sqrt(d2D * d2D + (hBS - hUT) * (hBS - hUT));
}

/**
 * Compute UMi/UMa breakpoint distance d'_BP.
 * Eq: d'_BP = 4 * h'_BS * h'_UT * fc / c
 *
 * @param hPrimeBS  Effective BS height = hBS - hE [m]
 * @param hPrimeUT  Effective UT height = hUT - hE [m]
 * @param fc_Hz     Center frequency [Hz]
 * @return Breakpoint distance [m]
 */
static double ComputeBreakpointDistance(double hPrimeBS, double hPrimeUT, double fc_Hz)
{
    static constexpr double c = 3.0e8;  // speed of light [m/s]
    return 4.0 * hPrimeBS * hPrimeUT * fc_Hz / c;
}

/**
 * Compute RMa breakpoint distance dBP.
 * Eq: dBP = 2*pi * hBS * hUT * fc / c
 */
static double ComputeRmaBreakpointDistance(double hBS, double hUT, double fc_Hz)
{
    static constexpr double c = 3.0e8;
    static constexpr double pi = M_PI;
    return 2.0 * pi * hBS * hUT * fc_Hz / c;
}

// ============================================================================
// UMa PATH LOSS (3GPP TR 38.901 Table 7.4.1-1)
// Reference: knowledge-base/01_channel_models_38901.md §3.2
// ============================================================================

/**
 * Compute UMa LOS path loss [dB].
 *
 * PL1 = 28.0 + 22*log10(d3D) + 20*log10(fc_GHz)   for d2D <= d'BP
 * PL2 = 28.0 + 40*log10(d3D) + 20*log10(fc_GHz)
 *       - 9*log10((d'BP)^2 + (hBS-hUT)^2)           for d2D > d'BP
 *
 * Shadow fading: σSF = 4 dB
 *
 * @param d2D      2D distance [m]
 * @param d3D      3D distance [m]
 * @param fc_GHz   Center frequency [GHz]
 * @param hBS      BS antenna height [m]
 * @param hUT      UT antenna height [m]
 * @return Path loss [dB] (without shadow fading)
 */
double GetUmaLosPathLoss(double d2D, double d3D,
                          double fc_GHz, double hBS, double hUT)
{
    static constexpr double hE = 1.0;   // effective environment height for UMa
    double hPrimeBS = hBS - hE;
    double hPrimeUT = hUT - hE;
    double fc_Hz = fc_GHz * 1.0e9;

    double dPrimeBP = ComputeBreakpointDistance(hPrimeBS, hPrimeUT, fc_Hz);

    double pl;
    if (d2D <= dPrimeBP) {
        // Region 1: before breakpoint
        pl = 28.0
           + 22.0 * std::log10(d3D)
           + 20.0 * std::log10(fc_GHz);
    } else {
        // Region 2: after breakpoint
        double bpTerm = std::sqrt(dPrimeBP * dPrimeBP + (hBS - hUT) * (hBS - hUT));
        pl = 28.0
           + 40.0 * std::log10(d3D)
           + 20.0 * std::log10(fc_GHz)
           - 9.0 * std::log10(dPrimeBP * dPrimeBP + (hBS - hUT) * (hBS - hUT));
    }

    return pl;
    // Shadow fading: add N(0, 4^2) in log domain at call site
}

/**
 * Compute UMa NLOS path loss [dB].
 *
 * PLUMa-NLOS = max(PLUMa-LOS, PL'UMa-NLOS)
 * PL'UMa-NLOS = 13.54 + 39.08*log10(d3D) + 20*log10(fc) - 0.6*(hUT-1.5)
 *
 * Shadow fading: σSF = 6 dB
 */
double GetUmaNlosPathLoss(double d2D, double d3D,
                           double fc_GHz, double hBS, double hUT)
{
    // Compute LOS as lower bound
    double plLos = GetUmaLosPathLoss(d2D, d3D, fc_GHz, hBS, hUT);

    // Compute NLOS candidate
    double plNlosPrime = 13.54
                       + 39.08 * std::log10(d3D)
                       + 20.0  * std::log10(fc_GHz)
                       - 0.6   * (hUT - 1.5);

    return std::max(plLos, plNlosPrime);
    // Shadow fading: add N(0, 6^2) in log domain at call site
}

// ============================================================================
// UMi STREET CANYON PATH LOSS (3GPP TR 38.901 Table 7.4.1-1)
// Reference: knowledge-base/01_channel_models_38901.md §3.3
// ============================================================================

/**
 * Compute UMi LOS path loss [dB].
 *
 * PL1 = 32.4 + 21*log10(d3D) + 20*log10(fc)         for d2D <= d'BP
 * PL2 = 32.4 + 40*log10(d3D) + 20*log10(fc)
 *       - 9.5*log10((d'BP)^2 + (hBS-hUT)^2)          for d2D > d'BP
 *
 * Shadow fading: σSF = 4 dB
 */
double GetUmiLosPathLoss(double d2D, double d3D,
                          double fc_GHz, double hBS, double hUT)
{
    static constexpr double hE = 1.0;   // effective environment height for UMi
    double hPrimeBS = hBS - hE;
    double hPrimeUT = hUT - hE;
    double fc_Hz = fc_GHz * 1.0e9;

    double dPrimeBP = ComputeBreakpointDistance(hPrimeBS, hPrimeUT, fc_Hz);

    double pl;
    if (d2D <= dPrimeBP) {
        pl = 32.4
           + 21.0 * std::log10(d3D)
           + 20.0 * std::log10(fc_GHz);
    } else {
        pl = 32.4
           + 40.0 * std::log10(d3D)
           + 20.0 * std::log10(fc_GHz)
           - 9.5  * std::log10(dPrimeBP * dPrimeBP + (hBS - hUT) * (hBS - hUT));
    }

    return pl;
}

/**
 * Compute UMi NLOS path loss [dB].
 *
 * PLUMi-NLOS = max(PLUMi-LOS, PL'UMi-NLOS)
 * PL'UMi-NLOS = 35.3*log10(d3D) + 22.4 + 21.3*log10(fc) - 0.3*(hUT-1.5)
 *
 * Shadow fading: σSF = 7.82 dB
 */
double GetUmiNlosPathLoss(double d2D, double d3D,
                           double fc_GHz, double hBS, double hUT)
{
    double plLos = GetUmiLosPathLoss(d2D, d3D, fc_GHz, hBS, hUT);

    double plNlosPrime = 35.3  * std::log10(d3D)
                       + 22.4
                       + 21.3  * std::log10(fc_GHz)
                       - 0.3   * (hUT - 1.5);

    return std::max(plLos, plNlosPrime);
}

// ============================================================================
// InH OFFICE PATH LOSS (3GPP TR 38.901 Table 7.4.1-1)
// Reference: knowledge-base/01_channel_models_38901.md §3.4
// ============================================================================

/**
 * Compute InH LOS path loss [dB].
 *
 * PLInH-LOS = 32.4 + 17.3*log10(d3D) + 20*log10(fc)
 * Shadow fading: σSF = 3 dB
 * Valid range: 1m ≤ d3D ≤ 150m
 */
double GetInhLosPathLoss(double d3D, double fc_GHz)
{
    return 32.4
         + 17.3 * std::log10(d3D)
         + 20.0 * std::log10(fc_GHz);
}

/**
 * Compute InH NLOS path loss [dB].
 *
 * PLInH-NLOS = max(PLInH-LOS, PL'InH-NLOS)
 * PL'InH-NLOS = 38.3*log10(d3D) + 17.30 + 24.9*log10(fc)
 * Shadow fading: σSF = 8.03 dB
 */
double GetInhNlosPathLoss(double d3D, double fc_GHz)
{
    double plLos = GetInhLosPathLoss(d3D, fc_GHz);

    double plNlosPrime = 38.3  * std::log10(d3D)
                       + 17.30
                       + 24.9  * std::log10(fc_GHz);

    return std::max(plLos, plNlosPrime);
}

// ============================================================================
// RMa PATH LOSS (3GPP TR 38.901 Table 7.4.1-1)
// Reference: knowledge-base/01_channel_models_38901.md §3.1
// ============================================================================

/**
 * Compute RMa LOS path loss [dB].
 *
 * PL1 = 20*log10(40π*d3D*fc/3) + min(0.03*h^1.72,10)*log10(d3D)
 *       - min(0.044*h^1.72,14.77) + 0.002*log10(h)*d3D
 *       for 10m ≤ d2D ≤ dBP   σSF = 4 dB
 *
 * PL2 = PL1(dBP) + 40*log10(d3D/dBP)
 *       for dBP ≤ d2D ≤ 10km  σSF = 6 dB
 *
 * @param d2D      2D distance [m]
 * @param d3D      3D distance [m]
 * @param fc_GHz   Center frequency [GHz]
 * @param hBS      BS antenna height [m] (default 35m)
 * @param hUT      UT antenna height [m] (default 1.5m)
 * @param h        Average building height [m] (default 5m)
 */
double GetRmaLosPathLoss(double d2D, double d3D, double fc_GHz,
                          double hBS, double hUT, double h)
{
    double fc_Hz = fc_GHz * 1.0e9;
    double dBP = ComputeRmaBreakpointDistance(hBS, hUT, fc_Hz);

    // PL1 helper
    auto ComputePL1 = [&](double dist3D) -> double {
        return 20.0 * std::log10(40.0 * M_PI * dist3D * fc_GHz / 3.0)
             + std::min(0.03 * std::pow(h, 1.72), 10.0) * std::log10(dist3D)
             - std::min(0.044 * std::pow(h, 1.72), 14.77)
             + 0.002 * std::log10(h) * dist3D;
    };

    if (d2D <= dBP) {
        return ComputePL1(d3D);
    } else {
        // PL2: PL1 at breakpoint + 40*log10(d3D/dBP_3D)
        double d3D_BP = Compute3dDistance(dBP, hBS, hUT);
        double pl1_at_BP = ComputePL1(d3D_BP);
        return pl1_at_BP + 40.0 * std::log10(d3D / d3D_BP);
    }
}

/**
 * Compute RMa NLOS path loss [dB].
 *
 * PLRMa-NLOS = max(PLRMa-LOS, PL'RMa-NLOS)
 * PL'RMa-NLOS = 161.04 - 7.1*log10(W) + 7.5*log10(h)
 *               - (24.37-3.7*(h/hBS)^2)*log10(hBS)
 *               + (43.42-3.1*log10(hBS))*(log10(d3D)-3)
 *               + 20*log10(fc) - (3.2*(log10(11.75*hUT))^2 - 4.97)
 * Shadow fading: σSF = 8 dB
 */
double GetRmaNlosPathLoss(double d2D, double d3D, double fc_GHz,
                           double hBS, double hUT, double h, double W)
{
    double plLos = GetRmaLosPathLoss(d2D, d3D, fc_GHz, hBS, hUT, h);

    double plNlosPrime =
        161.04
        - 7.1  * std::log10(W)
        + 7.5  * std::log10(h)
        - (24.37 - 3.7 * std::pow(h / hBS, 2)) * std::log10(hBS)
        + (43.42 - 3.1 * std::log10(hBS)) * (std::log10(d3D) - 3.0)
        + 20.0 * std::log10(fc_GHz)
        - (3.2 * std::pow(std::log10(11.75 * hUT), 2) - 4.97);

    return std::max(plLos, plNlosPrime);
}

// ============================================================================
// LOS PROBABILITY (Table 7.4.2-1)
// Reference: knowledge-base/01_channel_models_38901.md §4
// ============================================================================

/** UMa LOS probability. */
double GetUmaLosProb(double d2D_out, double hUT)
{
    if (d2D_out <= 18.0) {
        return 1.0;
    }

    // C'(hUT)
    double cPrime = 0.0;
    if (hUT > 13.0 && hUT <= 23.0) {
        cPrime = std::pow((hUT - 13.0) / 10.0, 1.5);
    }

    double baseTerm = 18.0 / d2D_out
                    + std::exp(-d2D_out / 63.0) * (1.0 - 18.0 / d2D_out);

    double heightTerm = 1.0 + cPrime
                      * (5.0 / 4.0)
                      * std::pow(d2D_out / 100.0, 3)
                      * std::exp(-d2D_out / 150.0);

    return baseTerm * heightTerm;
}

/** UMi LOS probability. */
double GetUmiLosProb(double d2D_out)
{
    if (d2D_out <= 18.0) {
        return 1.0;
    }
    return 18.0 / d2D_out
         + std::exp(-d2D_out / 36.0) * (1.0 - 18.0 / d2D_out);
}

/** RMa LOS probability. */
double GetRmaLosProb(double d2D_out)
{
    if (d2D_out <= 10.0) {
        return 1.0;
    }
    return std::exp(-(d2D_out - 10.0) / 1000.0);
}

/** InH Mixed Office LOS probability. */
double GetInhMixedOfficeLosProb(double d2D_in)
{
    if (d2D_in <= 1.2) {
        return 1.0;
    } else if (d2D_in < 6.5) {
        return std::exp(-(d2D_in - 1.2) / 4.7);
    } else {
        return std::exp(-(d2D_in - 6.5) / 32.6) * 0.32;
    }
}

/** InH Open Office LOS probability. */
double GetInhOpenOfficeLosProb(double d2D_in)
{
    if (d2D_in <= 5.0) {
        return 1.0;
    } else if (d2D_in <= 49.0) {
        return std::exp(-(d2D_in - 5.0) / 70.8);
    } else {
        return std::exp(-(d2D_in - 49.0) / 211.7) * 0.54;
    }
}

// ============================================================================
// O2I PENETRATION LOSS (Section 7.4.3)
// Reference: knowledge-base/01_channel_models_38901.md §5
// ============================================================================

/**
 * Compute O2I building penetration loss for UMa/UMi.
 *
 * PL_total = PL_b + PL_tw + PL_in + N(0, sigma_P^2)
 *
 * @param pl_outdoor  Basic outdoor path loss [dB]
 * @param fc_GHz      Center frequency [GHz]
 * @param d2D_in      Depth into building [m] (uniform 0-25m)
 * @param high_loss   true = high-loss model (IRR glass), false = low-loss
 * @return Total path loss [dB] (without random penetration component)
 */
double GetO2IBuildingPathLoss(double pl_outdoor, double fc_GHz,
                               double d2D_in, bool high_loss)
{
    // Material penetration losses [dB]
    double L_glass     = 2.0 + 0.2 * fc_GHz;
    double L_IRRglass  = 23.0 + 0.3 * fc_GHz;
    double L_concrete  = 5.0 + 4.0 * fc_GHz;

    double pl_tw;
    double sigma_P;

    if (!high_loss) {
        // Low-loss model: 30% standard glass + 70% concrete
        pl_tw = 5.0 - 10.0 * std::log10(
            0.3 * std::pow(10.0, -L_glass / 10.0)
          + 0.7 * std::pow(10.0, -L_concrete / 10.0));
        sigma_P = 4.4;
    } else {
        // High-loss model: 70% IRR glass + 30% concrete
        pl_tw = 5.0 - 10.0 * std::log10(
            0.7 * std::pow(10.0, -L_IRRglass / 10.0)
          + 0.3 * std::pow(10.0, -L_concrete / 10.0));
        sigma_P = 6.5;
    }

    double pl_in = 0.5 * d2D_in;

    // Return mean total (add N(0, sigma_P^2) at call site)
    return pl_outdoor + pl_tw + pl_in;
    // sigma_P is returned conceptually; add random component:
    // pl_total = GetO2IBuildingPathLoss(...) + N(0, sigma_P^2)
}

// ============================================================================
// SHADOW FADING VALUES BY SCENARIO (for reference)
// ============================================================================
struct ShadowFadingStd {
    const char* scenario;
    const char* condition;
    double sigma_dB;
};

static const ShadowFadingStd kShadowFadingTable[] = {
    {"RMa",  "LOS region 1",  4.0},
    {"RMa",  "LOS region 2",  6.0},
    {"RMa",  "NLOS",          8.0},
    {"UMa",  "LOS",           4.0},
    {"UMa",  "NLOS",          6.0},
    {"UMa",  "NLOS optional", 7.8},
    {"UMi",  "LOS",           4.0},
    {"UMi",  "NLOS",          7.82},
    {"UMi",  "NLOS optional", 8.2},
    {"InH",  "LOS",           3.0},
    {"InH",  "NLOS",          8.03},
    {"InH",  "NLOS optional", 8.29},
};
