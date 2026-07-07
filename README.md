# Integer-FP Optimization using gem5

This project explores code  optimizations that utilize idle floating-point execution units to accelerate integer heavy  workloads on a simulated RISC-V processor using gem5.

The goal is to improve instruction-level parallelism by converting selected integer operations into floating-point operations wherever possible and evaluating the resulting performance.

---

## Workloads

The following programs were analyzed:

- Polynomial Evaluation
- Factorial
- Matrix Multiplication

Each workload contains multiple implementations, including:

- Pure Integer
- Mixed Integer + Floating Point
- Pure Floating Point (where applicable)

Performance was evaluated using gem5 with execution time and architectural statistics.

---

## Repository Structure

```
src/
├── polynomial/
├── factorial/
└── matrix/

FINAL_REPORT.pdf
README.md
```

---

## Tools Used

- C
- gem5 Simulator
- RISC-V GCC

---

## Running

Compile:

```bash
riscv64-linux-gnu-gcc -static -O3 -o exe program.c
```

Run using gem5:

```bash
build/RISCV/gem5.opt configs/deprecated/example/se.py \
    --cpu-type=O3CPU \
    --caches \
    --l2cache \
    -c exe
```

View simulation statistics:

```bash
vim m5out/stats.txt
```

---

## Results

The mixed Integer + Floating Point implementations achieved measurable speedups for several workloads by utilizing otherwise idle floating-point execution units and increasing instruction-level parallelism.

Detailed methodology, experimental analysis, graphs, and observations are available in **FINAL_REPORT.pdf**.
