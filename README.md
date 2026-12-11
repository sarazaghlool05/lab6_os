# CC373: Operating Systems — Lab 6: CPU Scheduling Policies

A C++ implementation and visualizer for uniprocessor CPU scheduling algorithms, supporting both execution timeline tracing (`trace`) and performance metric reporting (`stats`).

## Supported Scheduling Policies

| ID | Policy | Description | Parameter |
| :--- | :--- | :--- | :--- |
| `1` | **FCFS** | First Come First Serve (Non-preemptive) | None |
| `2` | **RR** | Round Robin (Preemptive) | Quantum `q` (`2-q`) |
| `3` | **SPN** | Shortest Process Next (Non-preemptive) | None |
| `4` | **SRT** | Shortest Remaining Time (Preemptive) | None |
| `5` | **HRRN** | Highest Response Ratio Next (Non-preemptive) | None |
| `6` | **FB-1** | Multilevel Feedback Queue (`q = 1`) | None |
| `7` | **FB-2i** | Multilevel Feedback Queue (`q = 2^i`) | None |
| `8` | **Aging** | Xinu-style Priority Aging (Preemptive) | Quantum `q` (`8-q`) |

## Project Structure

- `Lab6.cpp` — Complete C++ source code implementing input parsing, all 8 scheduling policies, and output formatting.
- `Makefile` — Build script that compiles `Lab6.cpp` into the `lab6` executable.
- `README.md` — Build, execution, and testing instructions.

## Compilation

Build the `lab6` binary in the current directory using `make`:

```bash
make
```

To remove the compiled binary:

```bash
make clean
```

## Usage

The program reads input from `stdin` and writes output to `stdout`.

### Using Input Redirection
```bash
./lab6 < 01a-input.txt
```

### Using Piping and Verifying with `diff`
```bash
cat 01a-input.txt | ./lab6 | diff - 01a-output.txt
cat 01b-input.txt | ./lab6 | diff - 01b-output.txt
```
If `diff` produces no output, the test case passes completely.

## Input Format

1. **Mode:** `trace` (visual timeline) or `stats` (process metrics table).
2. **Policies:** Comma-separated list of policy IDs (e.g., `1,2-4,3,4,5,6,7` or `8-1`).
3. **Last Instant:** Integer specifying the end of the simulation timeline.
4. **Process Count:** Number of processes `N`.
5. **Process Lines (`N` lines):**
   - Policies `1`–`7`: `<Name>,<ArrivalTime>,<ServiceTime>`
   - Policy `8` (Aging): `<Name>,<ArrivalTime>,<InitialPriority>`