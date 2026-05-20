/**
 * @file channel_model_validation.cc
 * @brief Validation test cases for 3GPP TR 38.901 path loss implementations.
 *
 * These test cases can be used with NS-3's test framework OR run standalone
 * to validate that path loss implementations match 3GPP reference values.
 *
 * Reference: knowledge-base/01_channel_models_38901.md
 * Reference: knowledge-base/schemas/pathloss_models.json
 *
 * USAGE WITH GEMINI:
 *   "Use @knowledge-base/ns3-patterns/channel_model_validation.cc to verify
 *   that the modified path loss implementation produces correct values."
 */

#include <cmath>
#include <cassert>
#include <cstdio>
#include <cstring>

// ============================================================================
// REFERENCE VALUES (manually computed from TR 38.901 formulas)
// These are used as validation targets.
// ============================================================================

struct PathLossTestCase {
    const char* scenario;
    const char* condition;   // "LOS" or "NLOS"
    double d2D_m;
    double fc_GHz;
    double hBS_m;
    double hUT_m;
    double expected_PL_dB;   // reference value (no shadow fading)
    double tolerance_dB;     // acceptable deviation
};

// Reference values computed from the TR 38.901 formulas.
// Verify these against the 3GPP calibration results in Section 7.8.
static const PathLossTestCase kValidationCases[] = {
    // UMa LOS — Region 1 (before breakpoint), fc=3.5 GHz
    // d3D ≈ sqrt(100^2 + (25-1.5)^2) ≈ 102.7m
    // PL = 28.0 + 22*log10(102.7) + 20*log10(3.5)
    //    = 28.0 + 22*2.012 + 20*0.544
    //    = 28.0 + 44.27 + 10.88 = 83.15 dB
    {"UMa", "LOS", 100.0, 3.5, 25.0, 1.5, 83.15, 0.5},

    // UMa NLOS — d3D ≈ 302.6m, fc=3.5 GHz, hUT=1.5m
    // PL' = 13.54 + 39.08*log10(302.6) + 20*log10(3.5) - 0.6*(1.5-1.5)
    //     = 13.54 + 39.08*2.481 + 10.88 - 0.0
    //     = 13.54 + 97.0 + 10.88 = 121.4 dB
    // PL_LOS at same dist ≈ 96.4 dB → NLOS = max(96.4, 121.4) = 121.4 dB
    {"UMa", "NLOS", 300.0, 3.5, 25.0, 1.5, 121.4, 1.0},

    // UMi LOS — d3D ≈ 201.0m, fc=3.5 GHz
    // PL = 32.4 + 21*log10(201.0) + 20*log10(3.5)
    //    = 32.4 + 21*2.303 + 10.88 = 32.4 + 48.36 + 10.88 = 91.64 dB
    {"UMi", "LOS", 200.0, 3.5, 10.0, 1.5, 91.64, 0.5},

    // UMi NLOS — d3D ≈ 201.0m, fc=3.5 GHz, hUT=1.5m
    // PL' = 35.3*log10(201) + 22.4 + 21.3*log10(3.5) - 0.3*(1.5-1.5)
    //     = 35.3*2.303 + 22.4 + 21.3*0.544 - 0
    //     = 81.3 + 22.4 + 11.6 = 115.3 dB
    {"UMi", "NLOS", 200.0, 3.5, 10.0, 1.5, 115.3, 1.0},

    // InH LOS — d3D=30m, fc=28 GHz
    // PL = 32.4 + 17.3*log10(30) + 20*log10(28)
    //    = 32.4 + 17.3*1.477 + 20*1.447
    //    = 32.4 + 25.55 + 28.94 = 86.9 dB
    {"InH", "LOS", 30.0, 28.0, 3.0, 1.0, 86.9, 0.5},

    // InH NLOS — d3D=30m, fc=28 GHz
    // PL' = 38.3*log10(30) + 17.30 + 24.9*log10(28)
    //     = 38.3*1.477 + 17.30 + 24.9*1.447
    //     = 56.57 + 17.30 + 36.03 = 109.9 dB
    {"InH", "NLOS", 30.0, 28.0, 3.0, 1.0, 109.9, 0.5},
};

// ============================================================================
// VALIDATION RUNNER
// ============================================================================

// Forward declarations of functions from pathloss_template.cc
double GetUmaLosPathLoss(double d2D, double d3D, double fc_GHz, double hBS, double hUT);
double GetUmaNlosPathLoss(double d2D, double d3D, double fc_GHz, double hBS, double hUT);
double GetUmiLosPathLoss(double d2D, double d3D, double fc_GHz, double hBS, double hUT);
double GetUmiNlosPathLoss(double d2D, double d3D, double fc_GHz, double hBS, double hUT);
double GetInhLosPathLoss(double d3D, double fc_GHz);
double GetInhNlosPathLoss(double d3D, double fc_GHz);

static double Compute3dDistanceV(double d2D, double hBS, double hUT) {
    return std::sqrt(d2D * d2D + (hBS - hUT) * (hBS - hUT));
}

void RunValidation()
{
    int passed = 0, failed = 0;
    int n = sizeof(kValidationCases) / sizeof(kValidationCases[0]);

    printf("3GPP TR 38.901 Path Loss Validation\n");
    printf("=====================================\n");

    for (int i = 0; i < n; i++) {
        const PathLossTestCase& tc = kValidationCases[i];
        double d3D = Compute3dDistanceV(tc.d2D_m, tc.hBS_m, tc.hUT_m);

        double pl = 0.0;

        if (strcmp(tc.scenario, "UMa") == 0 && strcmp(tc.condition, "LOS") == 0) {
            pl = GetUmaLosPathLoss(tc.d2D_m, d3D, tc.fc_GHz, tc.hBS_m, tc.hUT_m);
        } else if (strcmp(tc.scenario, "UMa") == 0 && strcmp(tc.condition, "NLOS") == 0) {
            pl = GetUmaNlosPathLoss(tc.d2D_m, d3D, tc.fc_GHz, tc.hBS_m, tc.hUT_m);
        } else if (strcmp(tc.scenario, "UMi") == 0 && strcmp(tc.condition, "LOS") == 0) {
            pl = GetUmiLosPathLoss(tc.d2D_m, d3D, tc.fc_GHz, tc.hBS_m, tc.hUT_m);
        } else if (strcmp(tc.scenario, "UMi") == 0 && strcmp(tc.condition, "NLOS") == 0) {
            pl = GetUmiNlosPathLoss(tc.d2D_m, d3D, tc.fc_GHz, tc.hBS_m, tc.hUT_m);
        } else if (strcmp(tc.scenario, "InH") == 0 && strcmp(tc.condition, "LOS") == 0) {
            pl = GetInhLosPathLoss(d3D, tc.fc_GHz);
        } else if (strcmp(tc.scenario, "InH") == 0 && strcmp(tc.condition, "NLOS") == 0) {
            pl = GetInhNlosPathLoss(d3D, tc.fc_GHz);
        }

        double error = std::abs(pl - tc.expected_PL_dB);
        bool ok = (error <= tc.tolerance_dB);

        printf("[%s] %s-%s d2D=%.0fm fc=%.1fGHz: got=%.2f dB, expected=%.2f dB, error=%.2f dB %s\n",
               ok ? "PASS" : "FAIL",
               tc.scenario, tc.condition,
               tc.d2D_m, tc.fc_GHz,
               pl, tc.expected_PL_dB, error,
               ok ? "" : "<== MISMATCH");

        if (ok) passed++; else failed++;
    }

    printf("=====================================\n");
    printf("Result: %d/%d passed\n", passed, n);
    if (failed > 0) {
        printf("WARNING: %d validation cases failed. Review path loss implementation.\n", failed);
    }
}

// ============================================================================
// LOS PROBABILITY VALIDATION
// ============================================================================

struct LosProbTestCase {
    const char* scenario;
    double d2D_m;
    double hUT_m;
    double expected_prob;
    double tolerance;
};

static const LosProbTestCase kLosProbCases[] = {
    {"RMa",  5.0,   1.5, 1.0,   0.001},
    {"RMa",  10.0,  1.5, 1.0,   0.001},
    {"RMa",  100.0, 1.5, 0.910, 0.005},   // exp(-90/1000) = 0.9139
    {"RMa",  500.0, 1.5, 0.638, 0.005},   // exp(-490/1000) = 0.6126
    {"UMi",  10.0,  1.5, 1.0,   0.001},
    {"UMi",  18.0,  1.5, 1.0,   0.001},
    {"UMi",  50.0,  1.5, 0.536, 0.005},
    {"UMa",  18.0,  1.5, 1.0,   0.001},
    {"UMa",  100.0, 1.5, 0.421, 0.01},
};

// Forward declarations
double GetRmaLosProb(double d2D_out);
double GetUmiLosProb(double d2D_out);
double GetUmaLosProb(double d2D_out, double hUT);

void RunLosProbValidation()
{
    printf("\n3GPP TR 38.901 LOS Probability Validation\n");
    printf("==========================================\n");

    int n = sizeof(kLosProbCases) / sizeof(kLosProbCases[0]);
    for (int i = 0; i < n; i++) {
        const LosProbTestCase& tc = kLosProbCases[i];
        double prob = 0.0;

        if (strcmp(tc.scenario, "RMa") == 0)
            prob = GetRmaLosProb(tc.d2D_m);
        else if (strcmp(tc.scenario, "UMi") == 0)
            prob = GetUmiLosProb(tc.d2D_m);
        else if (strcmp(tc.scenario, "UMa") == 0)
            prob = GetUmaLosProb(tc.d2D_m, tc.hUT_m);

        double error = std::abs(prob - tc.expected_prob);
        bool ok = (error <= tc.tolerance);

        printf("[%s] %s d2D=%.0fm: got=%.4f, expected=%.4f %s\n",
               ok ? "PASS" : "FAIL",
               tc.scenario, tc.d2D_m,
               prob, tc.expected_prob,
               ok ? "" : "<== MISMATCH");
    }
}

int main()
{
    RunValidation();
    RunLosProbValidation();
    return 0;
}
