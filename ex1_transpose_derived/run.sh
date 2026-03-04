#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"
make
mpirun -np 2 ./transpose_ex1
