#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"
make
mpirun -np "${1:-4}" ./distrib_gd_ex2 -n "${2:-40000}" --epochs 2000 --lr 0.03 --tol 1e-2
