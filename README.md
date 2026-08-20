## CPU Scheduling Algorithms

This is a C++ console application that simulates Shortest Job First (SJF) and Round Robin (RR) CPU scheduling algorithms. I built this for my Operating Systems class to better understand how process scheduling works under the hood.

### What It Does

The program takes a list of processes from the user, including their arrival times and burst times. It then calculates the execution order and prints out a detailed table showing the Completion Time, Turnaround Time, and Waiting Time for each process. It also calculates the average waiting and turnaround times so you can compare the efficiency of both algorithms.

### Run It

You just need a standard C++ compiler. 
Compile the code:
g++ main.cpp -o scheduler

Run it:

./scheduler
The program will guide you through entering the process details.

### Built With

- C++
