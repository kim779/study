#!/bin/sh
# Regenerate TR usage / ledger svcd / US_ENC work list docs.
# usage: sh run.sh            (source side only; reuse map data in data/)
#        sh run.sh --maps     (also rescan compiled maps; needs MAP dir below)
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
SRC=D:/src/IBKS/src
MAP="C:/IBKS/IBK투자증권 HTS/map/IB"
MAPSRC=D:/src/IBKS/map_src
DOCS=$SRC/ibks/docs
cd "$HERE/data"
if [ "$1" = "--maps" ]; then
  python -I ../maptr2.py "$MAP" map_tr2.csv
  python -I ../mapdesc.py "$MAPSRC" mapdesc.json
  python -I ../ledmap.py "$MAP" led_map.csv
fi
python -I ../srctr.py "$SRC" map_tr2.csv src_tr.csv
python -I ../srcenc.py "$SRC" src_tr.csv src_tr2.csv
python -I ../ledsrc.py "$SRC" led_map.csv led_src.csv
python -I ../statscan.py "$SRC" stat_sites.csv
python -I ../report.py . "$DOCS/TR_Usage.md" "$DOCS/TR_Usage.csv"
cp TR_LedgerSvcd.csv "$DOCS/"
python -I ../byproj.py . "$DOCS/TR_ByProject.md"
python -I ../worklist.py . worklist.md "$DOCS/US_ENC_Worklist.csv"
echo "done. worklist table: $HERE/data/worklist.md"
