#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
make
mkdir -p results
rm -f results/timings.csv results/speedup.csv results/efficiency.csv

# For Toubkal-style runs, set MAX_PROCS=56. Local runs auto-cap to machine cores.
MAX_PROCS="${MAX_PROCS:-56}"
if command -v nproc >/dev/null 2>&1; then
  AVAIL="$(nproc)"
else
  AVAIL="$(sysctl -n hw.logicalcpu 2>/dev/null || echo 8)"
fi
if [ "$MAX_PROCS" -gt "$AVAIL" ]; then
  MAX_PROCS="$AVAIL"
fi

N_LIST="${N_LIST:-20000 80000 160000}"

P_LIST="1"
P=2
while [ "$P" -le "$MAX_PROCS" ]; do
  P_LIST="$P_LIST $P"
  P=$((P*2))
done

for N in $N_LIST; do
  for P in $P_LIST; do
    if [ "$P" -gt "$MAX_PROCS" ]; then
      continue
    fi
    echo "[benchmark] N=$N P=$P"
    mpirun -np "$P" ./distrib_gd_ex2 -n "$N" --epochs 2500 --lr 0.03 --tol 1e-2 --seed 42 --quiet --csv results/timings.csv
  done
done

echo "Timings saved to results/timings.csv"
