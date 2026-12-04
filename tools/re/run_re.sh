#!/usr/bin/env bash
# Full reverse-engineering pipeline: binary -> classes.json -> lifted pseudo-ObjC.
#
#   tools/re/run_re.sh <path/to/Mobimon binary> <work dir>
#
# Needs Ghidra 12.x and a JDK 25 (set GHIDRA_HOME and JAVA_HOME, or rely on
# the defaults below). Everything is written under <work dir>; nothing derived
# from the game is written into the repository.
set -euo pipefail

BIN=$(realpath "$1")
WORK=$(realpath -m "$2")
HERE=$(cd "$(dirname "$0")" && pwd)
GHIDRA_HOME=${GHIDRA_HOME:-$HOME/tools/ghidra_12.2_PUBLIC}
export JAVA_HOME=${JAVA_HOME:-$(ls -d "$HOME"/tools/jdk-25* 2>/dev/null | head -1)}
export GHIDRA_HEADLESS_MAXMEM=${GHIDRA_HEADLESS_MAXMEM:-6G}
HEADLESS="$GHIDRA_HOME/support/analyzeHeadless"
mkdir -p "$WORK/ghidra" "$WORK/re"
RE="$WORK/re"

echo "== 1/6 Objective-C metadata"
python3 -I "$HERE/objc_dump.py" "$BIN" -o "$RE/classes.json"

echo "== 2/6 method list"
python3 -I - "$RE/classes.json" "$RE/all_list.tsv" <<'EOF'
import json, sys
d = json.load(open(sys.argv[1]))
cats = [dict(name=f"{x['class']}+{x['name']}", instance_methods=x["instance_methods"], class_methods=x["class_methods"])
        for x in d["categories"]]
with open(sys.argv[2], "w") as f:
    for c in d["classes"] + cats:
        for kind, key in (("-", "instance_methods"), ("+", "class_methods")):
            for m in c[key]:
                if m["imp"]:
                    f.write(f"{m['imp']}\t{c['name']}\t{kind}\t{m['selector']}\n")
EOF

if [ ! -f "$WORK/ghidra/Micromon.gpr" ]; then
  echo "== 3/6 Ghidra import + analysis (several minutes)"
  "$HEADLESS" "$WORK/ghidra" Micromon -import "$BIN" -overwrite -analysisTimeoutPerFile 7200 > "$RE/analyze.log" 2>&1
  echo "== 3b   softfp calling convention"
  "$HEADLESS" "$WORK/ghidra" Micromon -process "$(basename "$BIN")" -noanalysis \
    -scriptPath "$HERE" -postScript SetSoftFP.java > "$RE/softfp.log" 2>&1
else
  echo "== 3/6 Ghidra project exists, skipping import"
fi
echo "== 3c   unique labels for CFStrings that print alike (no-op once done)"
"$HEADLESS" "$WORK/ghidra" Micromon -process "$(basename "$BIN")" -noanalysis \
  -scriptPath "$HERE" -postScript RenameCFStrings.java > "$RE/rename.log" 2>&1
grep -h 'RenameCFStrings:' "$RE/rename.log" || true

echo "== 4/6 decompile all methods (variadic calls given their real arguments for this run)"
rm -rf "$RE/decomp"
"$HEADLESS" "$WORK/ghidra" Micromon -process "$(basename "$BIN")" -noanalysis -readOnly \
  -scriptPath "$HERE" -postScript SetVarArgs.java -postScript SetVarArgCalls.java \
  -postScript DecompileList.java "$RE/all_list.tsv" "$RE/decomp" 1800 > "$RE/decomp.log" 2>&1
grep -h 'SetVarArgs: [0-9]\|SetVarArgCalls:\|DecompileList:' "$RE/decomp.log" || true

echo "== 5/6 CFString constants"
"$HEADLESS" "$WORK/ghidra" Micromon -process "$(basename "$BIN")" -noanalysis -readOnly \
  -scriptPath "$HERE" -postScript DumpCFStrings.java "$RE/cfstrings.json" > "$RE/cfs.log" 2>&1
grep -h 'DumpCFStrings:' "$RE/cfs.log" || true

echo "== 6/6 lift to pseudo-ObjC"
rm -rf "$RE/lifted"
python3 -I "$HERE/lift.py" "$RE/decomp" "$RE/lifted" --cfstrings "$RE/cfstrings.json" --classes "$RE/classes.json"
python3 -I "$HERE/class_groups.py" "$RE/classes.json"
