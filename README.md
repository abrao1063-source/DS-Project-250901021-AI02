# Nearest-Star and Sky-Region Search

### Linked List vs Uniform Grid vs Balanced KD-Tree

**Muhammad Abubakar** | Reg. No. 250901021 | Section AI02

Finds the nearest star, all stars in a radius and the brightest K stars in a
radius on 109,401 real stars (HYG v4.1). The same searches run on three data
structures written from scratch: a singly linked list (basic), a uniform 3D
grid (intermediate) and a balanced KD-tree (advanced).

## Build and run

You need g++ (C++14 or newer). Run every command from this folder.

Windows:

```
g++ -std=c++14 -O2 -static src/main.cpp src/benchmark.cpp src/star_loader.cpp src/linked_list.cpp src/grid.cpp src/kdtree.cpp -o stars.exe
.\stars.exe
```

If Windows cannot find `g++`, write `C:\MinGW\bin\g++.exe` instead. In VS Code, `Ctrl+Shift+B` builds it too.

Linux:

```
g++ -std=c++14 -O2 -static src/*.cpp -o stars.out
./stars.out
```

Menu: 1 nearest star, 2 stars in a radius, 3 run benchmark, 0 exit.
Try star id 0 (the Sun): the nearest star is Proxima Centauri.

## Benchmark and graphs

Menu option 4 overwrites `benchmarks/benchmark.csv`. It took about 15 seconds on
the Linux test machine and may take a few minutes on a slower PC. To draw the graphs again:

```
python -m pip install matplotlib
python data_scripts/plot_results.py
```

(On Windows, use `py` if `python` is not found.)

## Results at N = 109,401 (ms, measured on Linux)

| Work | Linked list | Grid | KD-tree |
|---|---|---|---|
| Build | 2.22 | 3.12 | 52.81 |
| 4,000 nearest | 2129.37 | 638.02 | 4.41 |
| 3,000 radius (r = 20 pc) | 1555.08 | 108.21 | 24.20 |
| 3,000 brightest-5 (r = 20 pc) | 1519.17 | 125.54 | 29.97 |
| Peak memory (MB) | 8.35 | 9.21 | 17.53 |

Full analysis: `report/report.pdf`

## Folders

| Folder | Content |
|---|---|
| `src/` | C++ code |
| `data/` | HYG star catalog (119,626 records) |
| `benchmarks/` | results (CSV, console output) and graphs (PNG) |
| `data_scripts/` | Python script that draws the graphs |
| `report/` | report (PDF, and the Markdown it was made from) |

## Dataset

HYG Star Database v4.1 by David Nash, CC BY-SA 4.0,
https://github.com/astronexus/HYG-Database
