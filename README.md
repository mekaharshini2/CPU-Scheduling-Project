
# CPU Scheduling Project

## Overview

This project implements and compares four CPU scheduling algorithms using C++ as part of an Operating Systems project.

The main objective is to evaluate scheduling performance using different metrics and study the impact of a custom scheduling approach called **AARS (Adaptive Aging-based Round Scheduling)**.

The project also includes multiple test cases, performance comparisons, optimization experiments, result files and graphical analysis.

## Algorithms Implemented

| Algorithm | Type | Description |
|---|---|---|
| SJF | Non-Preemptive | Selects the process with the shortest burst time. |
| SRTF | Preemptive | Selects the process with the shortest remaining time. |
| HRRN | Non-Preemptive | Selects the process with the highest response ratio. |
| AARS | Preemptive | Uses remaining burst time and waiting time to calculate dynamic priority. |

## AARS Scheduling Approach

AARS is a custom scheduling approach implemented in this project.

Its priority is calculated using:

Priority = (1 / Remaining Time) + (α × Waiting Time)

Where:
- Remaining Time = CPU burst time left for a process.
- Waiting Time = Time spent waiting in the ready queue.
- α (Alpha) = Aging factor.

A higher waiting time increases a process's priority, helping reduce starvation.

The implementation uses an aging factor of **α = 0.05**.

## Performance Evaluation Metrics

The algorithms are compared using:

- **Average Waiting Time (AWT):** Average time processes spend waiting in the ready queue.
- **Average Turnaround Time (ATAT):** Average time from process arrival to completion.
- **Average Response Time (ART):** Average time until a process first gets CPU execution.
- **Process Switches:** Number of transitions between different processes.
- **Starvation Analysis:** Examines whether processes experience excessive waiting.

## Test Cases

The project includes test scenarios covering:

1. Basic CPU scheduling.
2. All processes arriving at the same time.
3. Different process arrival times.
4. Long and short processes.
5. CPU idle time.
6. Additional starvation and optimization result analysis.

## Project Files

### C++ Source Files
- `sjf.cpp` – SJF implementation.
- `srtf.cpp` – SRTF implementation.
- `hrrn.cpp` – HRRN implementation.
- `aars.cpp` – AARS implementation.
- `aars_original.cpp` – Original AARS implementation.
- `compare.cpp` – Compares all four algorithms.
- `compare_original.cpp` – Original comparison implementation.
- `tune_aars.cpp` – AARS aging factor optimization.

### Analysis and Results
- `analyze_results.py` – Python-based performance analysis and graph generation.
- `all_test_results.csv` – Consolidated test results.
- `aars_optimization.txt` – Aging factor optimization results.
- `final_six_test_comparison.txt` – Performance comparison results.
- Other TXT files – Individual test outputs and optimization results.

### Graphs
The project includes graphical comparisons of:

- Average Response Time (ART).
- Average Turnaround Time (ATAT).
- Average Waiting Time (AWT).
- Process switches.

## Technologies Used

- C++
- Python
- Matplotlib
- CSV
- Operating Systems concepts

## How to Run

### 1. Compile a C++ program

For example, to run the comparison program:

```bash
g++ compare.cpp -o compare
```

### 2. Execute the program

On Linux / Ubuntu:

```bash
./compare
```

On Windows:

```bash
g++ compare.cpp -o compare.exe
compare.exe
```

### 3. Run individual algorithms

For example:

```bash
g++ sjf.cpp -o sjf
./sjf

g++ srtf.cpp -o srtf
./srtf

g++ hrrn.cpp -o hrrn
./hrrn

g++ aars.cpp -o aars
./aars
```

Enter the number of processes and their arrival time and burst time when prompted.

## Results and Analysis

The project evaluates all four scheduling algorithms across multiple test scenarios.

The collected results are used to compare waiting time, turnaround time, response time and process switches.

AARS aging factor experiments are also included to examine how different alpha values affect scheduling performance.

## Project Objective

To understand CPU scheduling techniques, compare their performance, investigate starvation, and implement and evaluate a custom aging-based scheduling approach.

---

**Developed as part of an Operating Systems academic project.**
