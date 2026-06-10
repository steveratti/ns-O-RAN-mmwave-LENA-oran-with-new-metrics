import os

f = "scratch/scenario-zero-with_parallel_loging.cc"
with open(f, "r") as file:
    c = file.read()

anchor = "// Assign IP address to UEs, and install applications"

code = """
    // --- PhD Patch: Restore IP Routing & RRC Attachment for ALL UEs ---
    for(uint32_t u=0; u < ueNodes.GetN(); ++u){
        Ptr<Ipv4StaticRouting> rt = ipv4RoutingHelper.GetStaticRouting(ueNodes.Get(u)->GetObject<Ipv4>());
        rt->SetDefaultRoute(epcHelper->GetUeDefaultGatewayAddress(), 1);
    }
    mmwaveHelper->AttachToClosestEnb(mcUeDevs, mmWaveEnbDevs, lteEnbDevs);
"""

if "AttachToClosestEnb" not in c:
    c = c.replace(anchor, anchor + code)
    with open(f, "w") as file:
        file.write(c)
    print("SUCCESS: Routing and Attach logic successfully restored!")
else:
    print("INFO: Code already has the attachment logic.")
