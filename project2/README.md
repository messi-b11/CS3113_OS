Project2 - CPU Scheduler Simulator

Overview

This program simulates a CPU scheduler. It implements a preemptive priority scheduler where:
- Higher numeric priority value = higher priority (preemptive).
- Processes with the same priority are scheduled using Round-Robin with the provided time quantum.
- A newly arriving higher-priority process immediately preempts the running process.
- When no process is ready the CPU is Idle.

Input format (from stdin or redirected file):
- First token: the letter `q` followed by the time quantum integer.
- Each subsequent line: `ID priority burst_time arrival_time` (space-separated).
  Example:
  q 10
  P1 40 20 0
  P2 30 25 25

Output produced (to stdout):
- Timeline lines: `Time start-end: ID (Priority X)` or `Time start-end: Idle`.
- Turnaround Time section (per process): completion - arrival.
- Waiting Time section (per process): turnaround - burst.
- CPU Utilization Time: `busy_time/last_time`.

Notes & assumptions
- The implementation was inferred from the provided `input.txt` and `output.txt` (no `project2.pdf` supplied).
- The program expects well-formed input.
- If two processes have the same arrival time and priority, they are enqueued in input order (stable).

Build & run (Windows PowerShell)

Compile:
```powershell
g++ -std=c++17 c:\dev\OS\PROJECT2\project2.cpp -O2 -o c:\dev\OS\PROJECT2\project2.exe
```
Run with sample input:
```powershell
Get-Content 'c:\dev\OS\PROJECT2\input.txt' | & 'c:\dev\OS\PROJECT2\project2.exe' > 'c:\dev\OS\PROJECT2\actual_output.txt'
```
Compare with expected output:
```powershell
Compare-Object (Get-Content 'c:\dev\OS\PROJECT2\output.txt') (Get-Content 'c:\dev\OS\PROJECT2\actual_output.txt')
```

Portability
- Replaced the non-portable `#include <bits/stdc++.h>` with explicit standard headers to avoid IntelliSense issues on Windows.

If you want
- I can add unit tests, or handle more edge cases (simultaneous arrivals with different priorities, zero burst times, etc.).
- I can change the output formatting to exactly match byte-for-byte the expected `output.txt` if your grader requires strict matching.
