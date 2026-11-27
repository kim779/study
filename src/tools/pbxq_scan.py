"""Scan IBKS sources for screens that call ledger TR piboPBxQ and list ledger service codes.

Maps : map_src/IB/**  (TRXCODE("piboPBxQ") + TRXH("NNC<svc8>") + script LEDGER.Svcd = "...")
C++  : src/APPL/<project>  (projects with any file containing pibopbxq; service literals in that project)
Output: CSV files in argv[1] (default: next to this script).
Usage : python -I pbxq_scan.py D:\src\IBKS\src\ibks\docs\pibopbxq
"""
import csv
import os
import re
import sys
from collections import defaultdict

ROOT = r"D:\src\IBKS"
MAP_ROOT = os.path.join(ROOT, "map_src", "IB")
OLD_MAP_ROOT = os.path.join(ROOT, "map_src", "map")
APPL_ROOT = os.path.join(ROOT, "src", "APPL")
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(os.path.abspath(__file__))

RE_TRX = re.compile(r'^\s*TRXCODE\("pibopbxq"\)', re.I | re.M)
RE_TRXH = re.compile(r'^\s*TRXH\("([^"]*)"\)', re.I | re.M)
RE_TITLE = re.compile(r'^\s*TITLE\("([^"]*)"\)', re.I | re.M)
RE_SVCD = re.compile(r'LEDGER\.Svcd\s*=\s*"([^"]*)"', re.I)
RE_SVC_LIT = re.compile(r'"(?:\d\d.)?([A-Z]{5}\d{3})"')
LOOKAHEAD = 80
RE_TR_SEND = re.compile(r'(?:SendTR|sendTR|SendTransaction|SetData|trc\s*,|LedgerTR)[^"]*"(pibo[A-Za-z0-9]{4})"', re.I)
RE_SVCD_VAR = re.compile(r'svcd\b[^;]*;', re.I)
SKIP_DIR = re.compile(r'(_back|back|test|bak|old|\(.*백업.*\))', re.I)


def read(path):
    with open(path, "rb") as f:
        data = f.read()
    for enc in ("cp949", "utf-8"):
        try:
            return data.decode(enc)
        except UnicodeDecodeError:
            pass
    return data.decode("cp949", errors="replace")


def svc_from_trxh(v):
    # "11CSONAQ411" -> ("11", "SONAQ411")
    # 2-digit code + 1 flag char (C or digit) + 8-char service, e.g. 11CSONAQ411, 315SACAT502
    m = re.match(r'^(\d\d.)([A-Z]{5}\d{3})$', v)
    return (m.group(1), m.group(2)) if m else ("", v)


def scan_maps(root):
    rows = []
    for dp, dn, fn in os.walk(root):
        for name in fn:
            p = os.path.join(dp, name)
            if "." in name or name.endswith("~"):
                continue
            t = read(p)
            if not RE_TRX.search(t):
                continue
            title = (RE_TITLE.search(t).group(1) if RE_TITLE.search(t) else "")
            trxhs = RE_TRXH.findall(t)
            svcds = [s for s in RE_SVCD.findall(t)
                     if not re.search(r"^\s*'", t[:0])]  # comment filter applied below
            # drop commented script lines
            svcds = []
            for line in t.splitlines():
                s = line.strip()
                if s.startswith("'"):
                    continue
                for m in RE_SVCD.finditer(line):
                    svcds.append(m.group(1))
            if not trxhs:
                rows.append((name, title, "", "", "TRXH none"))
            for h in trxhs:
                sysc, svc = svc_from_trxh(h)
                rows.append((name, title, sysc, svc, "TRXH"))
            for s in svcds:
                rows.append((name, title, "", s, "script LEDGER.Svcd"))
    return rows


def scan_appl(root):
    rows = []
    for proj in sorted(os.listdir(root)):
        pp = os.path.join(root, proj)
        if not os.path.isdir(pp) or SKIP_DIR.search(proj):
            continue
        files = []
        for dp, dn, fn in os.walk(pp):
            dn[:] = [d for d in dn if not SKIP_DIR.search(d)]
            for name in fn:
                if name.lower().endswith((".cpp", ".h")):
                    files.append(os.path.join(dp, name))
        texts = {f: read(f) for f in files}
        hit = [f for f, t in texts.items() if "pibopbxq" in t.lower()]
        if not hit:
            continue
        svcs = defaultdict(set)    # svc -> files
        trs = defaultdict(set)     # svc -> TR names sent within LOOKAHEAD lines after the literal
        dyn = []
        for f, t in texts.items():
            lines = t.splitlines()
            for i, line in enumerate(lines):
                s = line.strip()
                if s.startswith("//"):
                    continue
                found = False
                for m in RE_SVC_LIT.finditer(line):
                    svc = m.group(1)
                    if svc.startswith(("KOSPI", "KOSDA")):
                        continue
                    svcs[svc].add(os.path.basename(f))
                    found = True
                    for j in range(i, min(i + LOOKAHEAD, len(lines))):
                        if lines[j].strip().startswith("//"):
                            continue
                        mt = RE_TR_SEND.search(lines[j])
                        if mt:
                            trs[svc].add(mt.group(1).lower())
                            break
                if not found and RE_SVCD_VAR.search(line) and re.search(r'(Copy|memcpy|strncpy|sprintf|Format)', line):
                    dyn.append("%s: %s" % (os.path.basename(f), s[:120]))
        if not svcs:
            rows.append((proj, "", "", "", "pibopbxq used, service literal not found"))
        for s in sorted(svcs):
            tr = " ".join(sorted(trs[s])) if trs[s] else "?"
            rows.append((proj, s, tr, " ".join(sorted(svcs[s])), ""))
        for d in dyn:
            rows.append((proj, "", "", "", "dynamic svcd: " + d))
    return rows


def main():
    maps = scan_maps(MAP_ROOT)
    with open(os.path.join(OUT, "pibopbxq_maps.csv"), "w", newline="", encoding="utf-8-sig") as f:
        w = csv.writer(f)
        w.writerow(["map", "title", "sys", "service", "source"])
        w.writerows(sorted(maps))
    appl = scan_appl(APPL_ROOT)
    with open(os.path.join(OUT, "pibopbxq_appl.csv"), "w", newline="", encoding="utf-8-sig") as f:
        w = csv.writer(f)
        w.writerow(["project", "service", "sent_tr", "files", "note"])
        w.writerows(appl)

    # old tree comparison: maps under map_src/map with pibopbxq but not in map_src/IB
    cur = {r[0] for r in maps}
    old = {r[0] for r in scan_maps(OLD_MAP_ROOT)}
    only_old = sorted(old - cur)
    with open(os.path.join(OUT, "pibopbxq_only_old_tree.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(only_old))

    svc_maps = defaultdict(set)
    for r in maps:
        if r[3]:
            svc_maps[r[3]].add(r[0])
    svc_appl = defaultdict(set)
    for r in appl:
        if r[1] and ("pibopbxq" in r[2] or r[2] == "?"):
            svc_appl[r[1]].add(r[0] + ("" if "pibopbxq" in r[2] else " (TR?)"))
    with open(os.path.join(OUT, "pibopbxq_services.csv"), "w", newline="", encoding="utf-8-sig") as f:
        w = csv.writer(f)
        w.writerow(["service", "map_count", "maps", "appl_count", "appl_projects"])
        for s in sorted(set(svc_maps) | set(svc_appl)):
            w.writerow([s, len(svc_maps[s]), " ".join(sorted(svc_maps[s])),
                        len(svc_appl[s]), " | ".join(sorted(svc_appl[s]))])

    n_svc_appl = len([k for k in svc_appl if svc_appl[k]])
    n_svc_maps = len([k for k in svc_maps if svc_maps[k]])
    print("maps rows", len(maps), "map files", len(cur))
    print("no TRXH", [r[0] for r in maps if r[4] == "TRXH none"])
    print("script Svcd", [(r[0], r[3]) for r in maps if r[4].startswith("script")])
    print("appl projects", len({r[0] for r in appl}), "rows", len(appl))
    print("services: maps", n_svc_maps, "appl", n_svc_appl, "union", len(set(svc_maps) | set(svc_appl)))
    print("old-tree only maps", len(only_old), "old total", len(old))


if __name__ == "__main__":
    sys.exit(main())
