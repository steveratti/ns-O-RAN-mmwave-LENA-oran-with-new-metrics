import os

f = "scratch/scenario-zero-with_parallel_loging.cc"
with open(f, "r") as file:
    c = file.read()

anchor = "BasicEnergySourceHelper basicEnergySourceHelper;"

traffic_code = """
    // ====================================================================
    // --- PhD Patch: Guaranteed UDP Traffic Generation for ALL UEs ---
    // ====================================================================
    ApplicationContainer sinkApp;
    ApplicationContainer clientApp;
    for (uint32_t u = 0; u < ueNodes.GetN(); ++u) {
        uint16_t port = 5000 + u; // Unique port for each UE
        
        // 1. Install Packet Sink on UE
        PacketSinkHelper dlPacketSinkHelper("ns3::UdpSocketFactory", InetSocketAddress(Ipv4Address::GetAny(), port));
        sinkApp.Add(dlPacketSinkHelper.Install(ueNodes.Get(u)));

        // 2. Install UDP Client on Remote Host targeting the UE's IP
        UdpClientHelper dlClient(ueIpIface.GetAddress(u), port);
        dlClient.SetAttribute("Interval", TimeValue(MilliSeconds(2))); // ~6 Mbps throughput
        dlClient.SetAttribute("MaxPackets", UintegerValue(10000000));
        dlClient.SetAttribute("PacketSize", UintegerValue(1500));

        ApplicationContainer app = dlClient.Install(remoteHost);
        app.Get(0)->SetStartTime(MilliSeconds(100 + (u * 50))); // Staggered start to prevent ARP drops
        clientApp.Add(app);
    }
    sinkApp.Start(Seconds(0));

    BasicEnergySourceHelper basicEnergySourceHelper;
"""

if anchor in c and "Guaranteed UDP Traffic" not in c:
    c = c.replace(anchor, traffic_code)
    with open(f, "w") as file:
        file.write(c)
    print("SUCCESS: UDP Traffic Generator successfully restored for ALL 10 UEs!")
else:
    print("INFO: Traffic applications already exist or anchor missing.")
