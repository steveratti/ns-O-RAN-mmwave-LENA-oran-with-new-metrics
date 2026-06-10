import os

f = "src/mmwave/model/mmwave-enb-net-device.cc"
if not os.path.exists(f):
    print("Error: File not found")
    exit(1)

with open(f, "r") as file:
    c = file.read()

definition_code = """
// ====================================================================
// --- PhD Patch: Resolve Undefined Symbol for E2SM-KPM Metrics ---
// ====================================================================
namespace ns3 {
    namespace mmwave {
        std::map<uint64_t, double> g_bitRateDlKbpsPerImsi;
    }
}
"""

if "std::map<uint64_t, double> g_bitRateDlKbpsPerImsi;" not in c:
    with open(f, "a") as file:
        file.write(definition_code)
    print("SUCCESS: Missing global variable instantiated in memory. Linker error resolved!")
else:
    print("INFO: Variable already defined.")
