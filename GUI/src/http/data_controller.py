import os
import subprocess
from dataclasses import asdict

import requests
import json

import paramiko
from fastapi import APIRouter, Request, Depends
from fastapi.responses import JSONResponse
from fastapi.templating import Jinja2Templates

from src.simulation_objects.simulation import Simulation
from src.simulation_objects.simulation_manager import SimulationManager

influx_data_router = APIRouter()
templates = Jinja2Templates(directory="src/templates")


def get_simulation() -> Simulation:
    return SimulationManager.get_simulation()


@influx_data_router.get("/")
async def root(request: Request, simulation: Simulation = Depends(get_simulation)):
    host_ns3 = os.getenv('NS3_HOST')
    return templates.TemplateResponse(
        "chart.html",
        {
            "request": request,
            "ues": simulation.ues,
            "cells": simulation.cells,
            "sim_id": simulation.sim_id,
            "chart_dimensions": (simulation.max_x, simulation.max_y),
            "host_ns3": host_ns3,
        },
    )

@influx_data_router.get("/scenarios")
async def scenarios(request: Request):
    remote_host = os.getenv('NS3_HOST')
    response = requests.get( f'http://{remote_host}:38866')
    files = {}
    if response.status_code == 200:
        files = json.loads(response.text)
    else:
        files = {"0":"scratch/scenario-zero-with_parallel_loging.cc",
            "1":"scratch/scenario-one.cc",
            "2":"scratch/scenario-zero.cc"}
    return files

@influx_data_router.get("/refresh-data")
async def refresh_data(request: Request, simulation: Simulation = Depends(get_simulation)):
    SimulationManager.refresh_simulation()
    updated_simulation = SimulationManager.get_simulation()
    if (updated_simulation.number_of_ues == 0 or updated_simulation.number_of_cells == 0) and updated_simulation.simulation_status == 'on':
        updated_simulation.set_ue_cell_number()
    es_state = {}
    sinr = {}
    retx = {}
    prb = {}
    for cell in updated_simulation.cells:
        es_state[cell.cell_id] = cell.es_state
        prb[cell.cell_id] = cell.dlPrbUsage_percentage
    rsrp = {}
    rsrq = {}
    rssi = {}
    bler = {}
    spec_eff = {}
    harq = {}
    ul_thp = {}
    dl_thp = {}
    for ue in updated_simulation.ues:
        sinr[ue.ue_id] = ue.L3servingSINR_dB
        retx[ue.ue_id] = ue.ErrTotalNbrDl
        rsrp[ue.ue_id] = ue.NR_RSRP
        rsrq[ue.ue_id] = ue.NR_RSRQ
        rssi[ue.ue_id] = ue.NR_RSSI
        bler[ue.ue_id] = ue.BLER
        spec_eff[ue.ue_id] = ue.SpecEffDl
        harq[ue.ue_id] = ue.HarqErrRateDl
        ul_thp[ue.ue_id] = ue.UEThpUl
        dl_thp[ue.ue_id] = ue.UEThpDl
    print(updated_simulation.ues)
    return {
        "ues": [asdict(ue) for ue in updated_simulation.ues],
        "cells": [asdict(cell) for cell in updated_simulation.cells],
        "max_x_max_y": (updated_simulation.max_x, updated_simulation.max_y),
        "sim_id": updated_simulation.sim_id if updated_simulation.sim_id else 'off',
        "es_state": es_state,
        "sinr": sinr,
        "retx": retx,
        "prb": prb,
        "starting_power": updated_simulation.starting_power,
        "current_power": updated_simulation.current_power,
        "maxec": updated_simulation.maxec,
        "totalcurrec": updated_simulation.totalcurrec,
        "simulation_status": updated_simulation.simulation_status,
        "rsrp": rsrp,
        "rsrq": rsrq,
        "rssi": rssi,
        "bler": bler,
        "spec_eff": spec_eff,
        "harq": harq,
        "ul_thp": ul_thp,
        "dl_thp": dl_thp,
    }


@influx_data_router.post("/start_simulation")
async def start_simulation(request: Request):
    form_data = await request.json()
    SimulationManager.reset_simulation()
    remote_host = os.getenv('NS3_HOST')
    if not remote_host:
        print("NS3_HOST environment variable is not set.")
        return
    fields = [
        "e2TermIp",
        "hoSinrDifference",
        "indicationPeriodicity",
        "simTime",
        "KPM_E2functionID",
        "RC_E2functionID",
        "N_MmWaveEnbNodes",
        #"N_LteEnbNodes",
        "N_Ues",
        "CenterFrequency",
        "Bandwidth",
        "N_AntennasMcUe",
        "N_AntennasMmWave",
        "IntersideDistanceUEs",
        "IntersideDistanceCells"
    ]
    scenario = form_data.get('scenario')
    if not scenario:
        return
    flags = False
    if form_data.get('flags') == 'true':
        flags = True
    if form_data.get('flexric') == 'true':
        arguments = ' '
    else:
        arguments = '--enableE2FileLogging=1 '
    for field in fields:
        value = form_data.get(field)
        if value is not None:
            arguments += f"--{field}={value} "
        elif value is None and field == 'simTime':
            arguments += f"--simTime=100 "
    if flags:
        command = f'./ns3 run "{scenario} {arguments}"'
    else:
        command = f'./ns3 run "{scenario}"'
    command = f'curl -X POST -d \'{command}\' http://{remote_host}:38866'
    try:
        print(f'Sending start command: {command}')
        result = subprocess.run(command, shell=True, capture_output=True, text=True)
        print("Response from server:")
        print(result.stdout)
        scenario = os.path.split(scenario)[1].split(".")[0]
        SimulationManager.start_simulation(scenario)
    except Exception as e:
        print(f"An error occurred: {e}")
    number_of_ues = int(form_data.get('N_Ues', 2))
    number_of_cells = int(form_data.get('N_LteEnbNodes', 1)) + int(form_data.get('N_MmWaveEnbNodes', 4))
    if not flags:
        number_of_ues = 0
        number_of_cells = 0
    SimulationManager._simulation = Simulation(number_of_ues, number_of_cells)



@influx_data_router.post("/reset_simulation")
async def reset_simulation():
    SimulationManager.reset_simulation()
    return {"message": "Simulation reset"}


@influx_data_router.post("/stop_simulation")
async def stop_simulation():
    remote_host = os.getenv('NS3_HOST')
    scenario = SimulationManager.get_scenario()
    if not scenario:
        return    
    if not remote_host:
        print("NS3_HOST environment variable is not set.")
        return

    command = f"curl -X POST -d '{scenario}' http://{remote_host}:38867"

    try:
        print(f'Sending stop command: {command}')
        result = subprocess.run(command, shell=True, capture_output=True, text=True)
        print("Response from server:")
        print(result.stdout)
        SimulationManager.stop_simulation()
    except Exception as e:
        print(f"An error occurred: {e}")




@influx_data_router.get("/xapp-status")
async def xapp_status():
    import csv, os, glob
    xapp_dir = "/home/k2/flexric/build/examples/xApp/c/monitor"
    result = {"connected": False, "last_kpis": [], "handovers": []}
    kpi_file = os.path.join(xapp_dir, "all_kpis.csv")
    ho_file = os.path.join(xapp_dir, "handover_events.csv")
    if os.path.exists(kpi_file):
        result["connected"] = True
        try:
            with open(kpi_file, newline="") as f:
                rows = list(csv.DictReader(f))
                result["last_kpis"] = rows[-20:] if len(rows) > 20 else rows
        except Exception:
            pass
    if os.path.exists(ho_file):
        try:
            with open(ho_file, newline="") as f:
                rows = list(csv.DictReader(f))
                result["handovers"] = rows[-10:] if len(rows) > 10 else rows
        except Exception:
            pass
    return result


# ── Scenario parameter scanner ──────────────────────────────────────────────
@influx_data_router.get("/scan-scenario-params")
async def scan_scenario_params(scenario: str = ""):
    import re, glob
    ns3_base = "/home/k2/ns-O-RAN-flexric/mmwave-LENA-oran"
    scratch = os.path.join(ns3_base, "scratch")
    if not scenario:
        files = [f for f in os.listdir(scratch) if f.endswith(".cc")] if os.path.isdir(scratch) else []
        return {"scenarios": files, "params": []}
    for candidate in [scenario, os.path.join(scratch, scenario),
                      os.path.join(ns3_base, scenario)]:
        if os.path.exists(candidate):
            scenario_path = candidate
            break
    else:
        return {"error": f"Not found: {scenario}", "params": []}
    content = open(scenario_path).read()
    pattern = r'cmd\.AddValue\s*\(\s*"([^"]+)"\s*,\s*"([^"]*)"\s*,\s*(\w+)'
    params = []
    for m in re.finditer(pattern, content):
        name, desc, var = m.groups()
        dm = re.search(rf'(?:double|int|uint32_t|uint16_t|bool|std::string)\s+{re.escape(var)}\s*=\s*([^;]+);', content)
        params.append({"name": name, "description": desc, "variable": var,
                        "default": dm.group(1).strip() if dm else ""})
    return {"scenarios": [], "params": params}


# ── Launch All (ns-O-RAN + FlexRIC + xApp) ──────────────────────────────────
@influx_data_router.post("/launch-all")
async def launch_all(request: Request):
    form_data = await request.json()
    flexric = "/home/k2/flexric/build"
    xapp_type = form_data.get("xapp_type", "monitor")
    use_xterm = form_data.get("use_xterm", True)
    results = {}
    cmds = {
        "nearRT-RIC": f"{flexric}/nearRT-RIC",
        "xApp": (f"{flexric}/examples/xApp/c/ctrl/xapp_rc_handover_ctrl"
                 if xapp_type == "handover"
                 else f"{flexric}/examples/xApp/c/monitor/xapp_kpm_moni"),
    }
    for label, bin_path in cmds.items():
        log = f"/tmp/{label.replace(' ','_').lower()}.log"
        if use_xterm:
            cmd = f'xterm -title "{label}" -geometry 120x30 -e "bash -c \\"{bin_path} 2>&1 | tee {log}; exec bash\\"" &'
        else:
            cmd = f'nohup {bin_path} > {log} 2>&1 &'
        try:
            subprocess.Popen(cmd, shell=True)
            results[label] = {"status": "launched", "log": log}
        except Exception as e:
            results[label] = {"status": "error", "message": str(e)}
    # Open live KPI log viewer
    try:
        subprocess.Popen('xterm -title "KPI Live Log" -geometry 160x20 -e "bash -c \\"tail -f /tmp/xapp.log; bash\\"" &', shell=True)
        results["KPI Log Viewer"] = {"status": "opened"}
    except Exception as e:
        results["KPI Log Viewer"] = {"status": "error", "message": str(e)}
    return {"status": "launch sequence initiated", "results": results}


# ── xApp control (start / stop / status) ────────────────────────────────────
@influx_data_router.post("/xapp-control")
async def xapp_control(request: Request):
    form_data = await request.json()
    action = form_data.get("action", "status")
    xapp_type = form_data.get("xapp_type", "monitor")
    flexric = "/home/k2/flexric/build/examples/xApp/c"
    bins = {
        "monitor":  f"{flexric}/monitor/xapp_kpm_moni",
        "handover": f"{flexric}/ctrl/xapp_rc_handover_ctrl",
        "custom":   f"{flexric}/monitor/xapp_kpm_moni",
    }
    bin_path = bins.get(xapp_type, bins["monitor"])
    if action == "start":
        try:
            with open("/tmp/xapp_gui.log", "w") as log:
                p = subprocess.Popen(bin_path, shell=True, stdout=log, stderr=log)
            return {"status": "started", "pid": p.pid, "binary": bin_path}
        except Exception as e:
            return {"status": "error", "message": str(e)}
    elif action == "stop":
        subprocess.run("pkill -f xapp_kpm_moni; pkill -f xapp_rc_handover", shell=True)
        return {"status": "stopped"}
    else:
        r = subprocess.run("pgrep -fa 'xapp_kpm_moni|xapp_rc_handover'",
                           shell=True, capture_output=True, text=True)
        return {"status": "running" if r.stdout.strip() else "stopped",
                "pids": r.stdout.strip()}


# ── KPI CSV Export ───────────────────────────────────────────────────────────
@influx_data_router.get("/export-kpis")
async def export_kpis():
    import csv, io
    from influxdb import InfluxDBClient
    from fastapi.responses import Response
    client = InfluxDBClient(host='influxdb', port=8086, database='influx')
    out = io.StringIO()
    w = csv.writer(out)
    w.writerow(["timestamp", "ue_id", "metric", "value"])
    metrics = ["l3.rsrp.ueid", "drb.blercomposite.ueid", "drb.speceffdi.ueid",
               "drb.harqerrratedi.ueid", "drb.uethpdl.ueid", "drb.uethpul.ueid",
               "l3 serving sinr", "tb.errtotalnbrdl.1.ueid"]
    for ue_id in range(1, 10):
        for metric in metrics:
            mname = f"ue_{ue_id}_{metric}"
            try:
                rs = client.query(f'SELECT * FROM "{mname}" ORDER BY time DESC LIMIT 500')
                for pt in rs.get_points():
                    w.writerow([pt.get("time",""), ue_id, metric, pt.get("value","")])
            except Exception:
                pass
    return Response(content=out.getvalue(), media_type="text/csv",
                    headers={"Content-Disposition": "attachment; filename=ns_oran_kpis.csv"})


# ── FlexRIC status ───────────────────────────────────────────────────────────
@influx_data_router.get("/flexric-status")
async def flexric_status():
    r = subprocess.run("pgrep -fa nearRT-RIC", shell=True, capture_output=True, text=True)
    running = bool(r.stdout.strip())
    pid = r.stdout.strip().split()[0] if running else None
    log_tail = ""
    try:
        with open("/tmp/nearrt-ric.log") as f:
            log_tail = "".join(f.readlines()[-20:])
    except Exception:
        pass
    return {"running": running, "pid": pid, "log_tail": log_tail}


# ── Scenario file direct-patch (path loss, mobility, traffic) ───────────────
@influx_data_router.post("/patch-scenario")
async def patch_scenario(request: Request):
    import re, shutil as sh
    form_data = await request.json()
    ns3_base = "/home/k2/ns-O-RAN-flexric/mmwave-LENA-oran"
    scenario = form_data.get("scenario_path", "")
    candidates = [scenario,
                  os.path.join(ns3_base, "scratch", scenario),
                  os.path.join(ns3_base, scenario)]
    path = next((p for p in candidates if os.path.exists(p)), None)
    if not path:
        return JSONResponse({"error": f"Not found: {scenario}"}, status_code=404)
    content = open(path).read()
    sh.copy(path, path + ".bak_gui")
    changes = []

    PL_MODELS = {
        "UMi": ("ThreeGppUmiStreetCanyonPropagationLossModel",
                "ThreeGppUmiStreetCanyonChannelConditionModel"),
        "UMa": ("ThreeGppUmaPropagationLossModel",
                "ThreeGppUmaChannelConditionModel"),
        "RMa": ("ThreeGppRmaPropagationLossModel",
                "ThreeGppRmaChannelConditionModel"),
        "InH": ("ThreeGppIndoorOfficePropagationLossModel",
                "ThreeGppIndoorMixedOfficeChannelConditionModel"),
    }
    pl = form_data.get("path_loss_model")
    if pl and pl in PL_MODELS:
        plm, ccm = PL_MODELS[pl]
        content = re.sub(r'SetPathlossModelType\("ns3::[^"]+"\)',
                         f'SetPathlossModelType("ns3::{plm}")', content)
        content = re.sub(r'SetChannelConditionModelType\("ns3::[^"]+"\)',
                         f'SetChannelConditionModelType("ns3::{ccm}")', content)
        changes.append(f"Path loss model → {pl} ({plm})")

    shadowing = form_data.get("shadowing")
    if shadowing is not None:
        val = "true" if str(shadowing).lower() in ("true","1","yes") else "false"
        content = re.sub(
            r'("ns3::ThreeGppPropagationLossModel::ShadowingEnabled"\s*,\s*BooleanValue\()(?:true|false)(\))',
            rf'\g<1>{val}\g<2>', content)
        changes.append(f"Shadowing → {val}")

    speed_min = form_data.get("speed_min")
    speed_max = form_data.get("speed_max")
    if speed_min:
        content = re.sub(r'(speed->SetAttribute\("Min",\s*DoubleValue\()[^)]+\)',
                         rf'\g<1>{speed_min})', content)
        changes.append(f"UE speed min → {speed_min} m/s")
    if speed_max:
        content = re.sub(r'(speed->SetAttribute\("Max",\s*DoubleValue\()[^)]+\)',
                         rf'\g<1>{speed_max})', content)
        changes.append(f"UE speed max → {speed_max} m/s")

    pkt_interval = form_data.get("pkt_interval_us")
    if pkt_interval:
        content = re.sub(r'(SetAttribute\("Interval",\s*TimeValue\(MicroSeconds\()[^)]+\)\))',
                         rf'SetAttribute("Interval", TimeValue(MicroSeconds({pkt_interval})))', content)
        changes.append(f"Packet interval → {pkt_interval} μs")

    pkt_size = form_data.get("pkt_size")
    if pkt_size:
        content = re.sub(r'(SetAttribute\("PacketSize",\s*UintegerValue\()[^)]+\)',
                         rf'\g<1>{pkt_size})', content)
        changes.append(f"Packet size → {pkt_size} bytes")

    ch_period = form_data.get("channel_update_ms")
    if ch_period:
        content = re.sub(r'(ThreeGppChannelModel::UpdatePeriod",\s*TimeValue\s*\(\s*MilliSeconds\()[^)]+\)',
                         rf'\g<1>{ch_period})', content)
        changes.append(f"Channel update → {ch_period} ms")

    harq = form_data.get("harq_enabled")
    if harq is not None:
        val = "true" if str(harq).lower() in ("true","1","yes") else "false"
        content = re.sub(r'bool harqEnabled = (?:true|false);',
                         f'bool harqEnabled = {val};', content)
        changes.append(f"HARQ → {val}")

    open(path, 'w').write(content)
    return {"status": "patched", "file": path, "changes": changes,
            "note": "Rebuild ns3 binary to apply: cd mmwave-LENA-oran && ./ns3 build"}


# ── Auto-Tune: analyse live KPIs → recommend parameter adjustments ───────────
@influx_data_router.post("/auto-tune")
async def auto_tune():
    from influxdb import InfluxDBClient
    client = InfluxDBClient(host='influxdb', port=8086, database='influx')
    bler_vals, rsrp_vals = [], []
    for ue_id in range(1, 10):
        for metric, store in [("drb.blercomposite.ueid", bler_vals),
                               ("l3.rsrp.ueid", rsrp_vals)]:
            try:
                rs = client.query(
                    f'SELECT mean("value") FROM "ue_{ue_id}_{metric}" WHERE time > now() - 5m')
                for pt in rs.get_points():
                    v = pt.get("mean")
                    if v is not None:
                        store.append(float(v))
            except Exception:
                pass

    avg_bler = sum(bler_vals)/len(bler_vals) if bler_vals else None
    avg_rsrp = sum(rsrp_vals)/len(rsrp_vals) if rsrp_vals else None
    recs, issues = {}, []

    if avg_bler is not None:
        if avg_bler > 0.3:
            issues.append(f"High BLER {avg_bler:.1%} — severe packet loss")
            recs["hoSinrDifference"] = {"value": "2", "reason": "Lower HO threshold → faster handover"}
            recs["indicationPeriodicity"] = {"value": "0.2", "reason": "Faster E2 reports → quicker reaction"}
            recs["path_loss_model"] = {"value": "UMi", "reason": "UMi model better for dense small-cell"}
        elif avg_bler > 0.1:
            issues.append(f"Moderate BLER {avg_bler:.1%}")
            recs["hoSinrDifference"] = {"value": "3", "reason": "Keep default HO threshold"}
        else:
            issues.append(f"Good BLER {avg_bler:.1%}")

    if avg_rsrp is not None:
        if avg_rsrp < -100:
            issues.append(f"Weak RSRP {avg_rsrp:.1f} dBm — poor coverage")
            recs["IntersideDistanceCells"] = {"value": "500", "reason": "Reduce cell ISD → improve coverage"}
            recs.setdefault("path_loss_model", {"value": "UMi", "reason": "UMi suits dense urban weak-signal"})
        elif avg_rsrp < -85:
            issues.append(f"Moderate RSRP {avg_rsrp:.1f} dBm")
            recs["IntersideDistanceCells"] = {"value": "750", "reason": "Slightly reduce ISD"}
        else:
            issues.append(f"Good RSRP {avg_rsrp:.1f} dBm")

    if not issues:
        issues.append("No live KPI data — run simulation first")

    return {"avg_bler": round(avg_bler,4) if avg_bler else None,
            "avg_rsrp": round(avg_rsrp,2) if avg_rsrp else None,
            "issues": issues, "recommendations": recs}
