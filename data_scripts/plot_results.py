# Draws 4 graphs from benchmarks/benchmark.csv
# Run from the project folder: python data_scripts/plot_results.py
import csv
import matplotlib
matplotlib.use("Agg")    # save to files, no window needed
import matplotlib.pyplot as plt

rows = list(csv.DictReader(open("benchmarks/benchmark.csv")))
styles = {"list": ("Linked list", "#257de0", "o"),
          "grid": ("Grid", "#f47230", "s"),
          "kdtree": ("KD-tree", "#00b894", "^")}

# column in the CSV, title, label of the y axis, log scale?
graphs = [("build_ms", "Build time", "ms", True),
          ("nearest_ms", "4,000 nearest-star searches", "ms", True),
          ("radius_ms", "3,000 radius searches (r = 20 pc)", "ms", True),
          ("peak_mem_mb", "Peak memory during build", "MB", False)]

for column, title, unit, log in graphs:
    plt.figure(figsize=(6, 3.8))
    for name, (label, color, marker) in styles.items():
        x = [int(r["n"]) for r in rows if r["structure"] == name]
        y = [float(r[column]) for r in rows if r["structure"] == name]
        plt.plot(x, y, color=color, marker=marker, markersize=8, linewidth=2, label=label)
    if log:
        plt.yscale("log")
        unit += " (log scale)"
    plt.title(title)
    plt.xlabel("Number of stars (N)")
    plt.ylabel(unit)
    plt.legend()
    plt.grid(alpha=0.3)
    plt.tight_layout()
    file = "benchmarks/plot_" + column + ".png"
    plt.savefig(file, dpi=150)
    plt.close()
    print("Saved", file)