# CC373: Operating Systems — Lab 6: CPU Scheduling Policies

A C++ implementation and visualizer for standard uniprocessor CPU scheduling algorithms, supporting both execution timeline tracing (`trace`) and performance metric reporting (`stats`).

## Supported Scheduling Policies

| ID | Policy | Description | Parameter |
| :--- | :--- | :--- | :--- |
| `1` | **FCFS** | First Come First Serve (Non-preemptive) | None |
| `2` | **RR** | Round Robin (Preemptive) | Quantum `q` (`2-q`) |
| `3` | **SPN** | Shortest Process Next (Non-preemptive) | None |
| `4` | **SRT** | Shortest Remaining Time (Preemptive) | None |
| `5` | **HRRN** | Highest Response Ratio Next (Non-preemptive) | None |
| `6` | **FB-1** | Multilevel Feedback Queue ($q = 1$) | None |
| `7` | **FB-2i** | Multilevel Feedback Queue ($q = 2^i$) | None |
| `8` | **Aging** | Xinu-style Priority Aging (Preemptive) | Quantum `q` (`8-q`) |

## Project Structure

- `Lab6.cpp` — Complete C++ source code implementing input parsing, all 8 scheduling policies, and output formatting.
- `Makefile` — Build script that compiles `Lab6.cpp` into the `lab6` executable.
- `README.md` — Build, execution, and testing instructions.

## Compilation

Build the `lab6` binary in the root directory using `make`:

```bash
make