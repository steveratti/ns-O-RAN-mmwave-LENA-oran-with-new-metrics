#ifndef MMWAVE_KPI_GLOBALS_H
#define MMWAVE_KPI_GLOBALS_H
/**
 * mmwave-kpi-globals.h  — Custom per-UE KPI extern declarations.
 * Canonical DEFINITIONS: mmwave-enb-net-device.cc lines 83-125.
 *
 * Types confirmed from source:
 *   g_blerPerUe / g_specEffPerUe / g_harqErrRatePerUe  -> map<uint64_t, double>  (key=IMSI)
 *   g_rsrpPerUe / g_rlcDelayPerUe                      -> map<uint16_t, double>  (key=RNTI)
 *
 * Include this in any consumer OUTSIDE the mmwave module.
 * lte-enb-net-device.cc uses raw extern lines instead (already compiled in same lib).
 */
#include <map>
#include <cstdint>
namespace ns3 {
  extern std::map<uint64_t, double> g_blerPerUe;
  extern std::map<uint64_t, double> g_specEffPerUe;
  extern std::map<uint64_t, double> g_harqErrRatePerUe;
  extern std::map<uint16_t, double> g_rsrpPerUe;
  extern std::map<uint16_t, double> g_rlcDelayPerUe;
} // namespace ns3
#endif // MMWAVE_KPI_GLOBALS_H
