# CPU Scheduling Algorithms Simulator

This project is a C++ simulation of two fundamental CPU scheduling algorithms: Shortest Job First (SJF) and Round Robin (RR). It was developed as a term project for my Operating Systems course. The program calculates and displays execution metrics like Completion Time, Turnaround Time, and Waiting Time for multiple processes.

## Features
- **SJF (Shortest Job First):** Implements the non-preemptive SJF algorithm, scheduling processes based on their burst times.
- **Round Robin (RR):** Simulates a time-sharing environment using a user-defined time quantum.
- **Dynamic Input:** Users can dynamically specify the number of processes, arrival times, burst times, and the time quantum.
- **Metric Calculation:** Automatically computes and displays AT (Arrival Time), BT (Burst Time), CT (Completion Time), TAT (Turnaround Time), and WT (Waiting Time) in a clean tabular format.
- **Averages:** Calculates average waiting and turnaround times for performance evaluation.

## How to Run
1. Compile the source code using a C++ compiler (e.g., g++).
   ```bash
   g++ main.cpp -o cpu_scheduler
