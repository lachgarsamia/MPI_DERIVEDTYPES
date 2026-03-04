# TP6 - MPI Derived Types

Student: **Samia Lachgar**  
College: **College of Computing, UM6P**

This project implements TP6 with modular code and reproducible outputs.

## Structure

- `common/`: shared MPI helpers, CSV I/O, timing
- `ex1_transpose_derived/`: matrix transposition with derived datatypes
- `ex2_distributed_gd/`: distributed gradient descent with `MPI_Type_create_struct`
- `report/`: LaTeX report + figures

## Exercise 1

```bash
cd ex1_transpose_derived
./run.sh | tee results/output.txt
```

## Exercise 2

Single run:

```bash
cd ex2_distributed_gd
./run.sh 4 40000 | tee results/single_run.txt
```

Benchmark + plots:

```bash
cd ex2_distributed_gd
bash scripts/benchmark.sh
python3 scripts/plot.py results/timings.csv
```

Outputs:

- `results/timings.csv`
- `results/speedup.csv`
- `results/efficiency.csv`
- `results/speedup.png`
- `results/efficiency.png`
- copied figures: `report/figs/ex2_speedup.png`, `report/figs/ex2_efficiency.png`

## Report

```bash
cd report
pdflatex main.tex
pdflatex main.tex
```

