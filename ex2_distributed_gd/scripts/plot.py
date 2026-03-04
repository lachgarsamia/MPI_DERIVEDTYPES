#!/usr/bin/env python3
import csv
import os
import sys
from collections import defaultdict

import matplotlib.pyplot as plt


def read_timings(path):
    rows = []
    with open(path, newline="", encoding="utf-8") as f:
        r = csv.DictReader(f)
        for row in r:
            rows.append(
                {
                    "N": int(row["N"]),
                    "P": int(row["P"]),
                    "time": float(row["time"]),
                    "epochs": int(row["epochs"]),
                    "mse": float(row["mse"]),
                }
            )
    return rows


def compute_metrics(rows):
    by_n = defaultdict(dict)
    for row in rows:
        by_n[row["N"]][row["P"]] = row["time"]

    speedup = []
    efficiency = []

    for n, times in sorted(by_n.items()):
        if 1 not in times:
            continue
        t1 = times[1]
        for p, tp in sorted(times.items()):
            s = t1 / tp
            e = s / p
            speedup.append((n, p, s))
            efficiency.append((n, p, e))

    return speedup, efficiency


def write_metric_csv(path, header, rows):
    with open(path, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(header)
        w.writerows(rows)


def plot_metric(rows, ylabel, out_path):
    series = defaultdict(lambda: ([], []))
    for n, p, v in rows:
        series[n][0].append(p)
        series[n][1].append(v)

    plt.figure(figsize=(8, 5))
    for n in sorted(series.keys()):
        px, vx = series[n]
        plt.plot(px, vx, marker="o", label=f"N={n}")

    plt.xlabel("MPI Processes (P)")
    plt.ylabel(ylabel)
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(out_path, dpi=150)
    plt.close()


def main():
    timings = sys.argv[1] if len(sys.argv) > 1 else "results/timings.csv"
    out_dir = os.path.dirname(timings) or "."

    rows = read_timings(timings)
    speedup, efficiency = compute_metrics(rows)

    speedup_csv = os.path.join(out_dir, "speedup.csv")
    eff_csv = os.path.join(out_dir, "efficiency.csv")
    speedup_png = os.path.join(out_dir, "speedup.png")
    eff_png = os.path.join(out_dir, "efficiency.png")

    write_metric_csv(speedup_csv, ["N", "P", "speedup"], speedup)
    write_metric_csv(eff_csv, ["N", "P", "efficiency"], efficiency)

    plot_metric(speedup, "Speedup S(P)", speedup_png)
    plot_metric(efficiency, "Efficiency E(P)", eff_png)

    report_figs = os.path.normpath(os.path.join(out_dir, "../../report/figs"))
    os.makedirs(report_figs, exist_ok=True)

    for src, dst in [
        (speedup_png, os.path.join(report_figs, "ex2_speedup.png")),
        (eff_png, os.path.join(report_figs, "ex2_efficiency.png")),
    ]:
        with open(src, "rb") as fsrc, open(dst, "wb") as fdst:
            fdst.write(fsrc.read())

    print(f"Saved: {speedup_csv}, {eff_csv}, {speedup_png}, {eff_png}")


if __name__ == "__main__":
    main()
