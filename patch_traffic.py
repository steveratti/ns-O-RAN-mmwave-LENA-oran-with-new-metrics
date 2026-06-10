import re, os

f = os.path.expanduser("~/ns-O-RAN-flexric/mmwave-LENA-oran/scratch/scenario-zero-with_parallel_loging.cc")
with open(f, "r") as file:
    c = file.read()

# 1. Fix Port Contention: Replace fixed port 1234 with '1234 + u' for unique ports per UE
c = re.sub(r'Ipv4Address::GetAny\(\),\s*1234\)', 'Ipv4Address::GetAny(), 1234 + u)', c)
c = re.sub(r'ueIpIface\.GetAddress\(u\),\s*1234\)', 'ueIpIface.GetAddress(u), 1234 + u)', c)

# 2. Fix Throughput Metrics: Increase packet size to 1024 and frequency to 1ms
c = re.sub(r'UintegerValue\(200\)\);\s*//defult 1280', 'UintegerValue(1024)); // PhD Patch', c)
c = re.sub(r'TimeValue\(MicroSeconds\(500\)\)', 'TimeValue(MilliSeconds(1))', c)

# 3. Fix ARP Queues: Stagger the start time of each UE by 50ms instead of starting all at 100ms
target_start = "clientApp.Start(MilliSeconds(100));"
stagger_code = "for(uint32_t idx=0; idx < clientApp.GetN(); ++idx) { clientApp.Get(idx)->SetStartTime(MilliSeconds(100 + (idx*50))); }"
c = c.replace(target_start, stagger_code)

with open(f, "w") as file:
    file.write(c)

print("\n[+] SUCCESS: Unique ports, larger packets, and staggered timings applied to all UEs!\n")
