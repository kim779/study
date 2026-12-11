import os, re, sys, json
root, out = sys.argv[1], sys.argv[2]
d = {}
for dp, _, fs in os.walk(root):
    for f in fs:
        if f in d or len(f) != 8: continue
        try: b = open(os.path.join(dp, f), 'rb').read(3000)
        except: continue
        m = re.search(rb'MAPDESC\("([^"]*)"\)', b)
        if m: d[f.upper()] = m.group(1).decode('cp949', 'replace')
json.dump(d, open(out, 'w', encoding='utf-8'), ensure_ascii=False)
print(len(d))
