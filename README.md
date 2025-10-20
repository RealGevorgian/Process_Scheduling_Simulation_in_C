# Process Scheduling Simulation in C

This project implements First Come First Served (FCFS) and Shortest Job First (SJF) scheduling algorithms in C, simulating basic process scheduling behavior of operating systems. It demonstrates core scheduling concepts such as waiting time, turnaround time, response time, and Gantt chart visualization.

Repository Link: [Process_Scheduling_Simulation_in_C](https://github.com/RealGevorgian/Process_Scheduling_Simulation_in_C.git)

**Author:** [Gevorg Gevorgyan](https://github.com/RealGevorgian)

## Overview

This project simulates two **CPU scheduling algorithms** in C:

1. **First Come First Served (FCFS)**
2. **Shortest Job First (SJF)**

The program calculates and displays for each process:

* Turnaround Time
* Waiting Time
* Response Time

It also prints a **Gantt Chart** and computes the **average times** for both algorithms.


---

## Project Structure

```
Process_Scheduling_Simulation_in_C/
│
├── src/
│   ├── main.c                 # Main source file with FCFS and SJF implementations
│
├── examples/
│   ├── sample_input.txt       # Example input for testing
│   ├── sample_output_fcfs.txt # Example FCFS output
│   ├── sample_output_sjf.txt  # Example SJF output
│
├── screenshots/
│   ├── sample_input.png       # Sample input prompt
│   ├── fcfs_screenshot.png    # FCFS algorithm output
│   ├── sjf_screenshot.png     # SJF algorithm output
│
├── .gitignore                 # Ignore unnecessary files (e.g., binaries, temp files)
└── README.md                  # Project documentation
```

---

## Compilation & Execution

### **1. Navigate to the source directory:**

```bash
cd src
```

### **2. Compile the program:**

```bash
gcc main.c -o main
```

### **3. Run the executable:**

```bash
./main
```

---

## Example Input & Output

### **Input (sample_input.txt)**

```
4
0 8
1 4
2 9
3 5
```

### **Output: FCFS (sample_output_fcfs.txt)**

```
========| First Come First Served (FCFS) |========
The Gantt Chart -> | P1 | P2 | P3 | P4 |
PID	AT	BT	WT	TAT	RT
1	0	8	0	8	0
2	1	4	7	11	7
3	2	9	10	19	10
4	3	5	18	23	18

The Average Waiting Time -> 8.75
The Average Turnaround Time -> 15.25
Average Response Time -> 8.75
```

### **Output: SJF (sample_output_sjf.txt)**

```
========| Shortest Job First (SJF) |========
The Gantt Chart -> | P1 | P2 | P4 | P3 |
PID	AT	BT	WT	TAT	RT
1	0	8	0	8	0
2	1	4	7	11	7
4	3	5	9	14	9
3	2	9	15	24	15

The Average Waiting Time -> 7.75
The Average Turnaround Time -> 14.25
Average Response Time -> 7.75
```

---

## Features

* Implements **two core scheduling algorithms**: FCFS & SJF (non-preemptive)
* Displays **Gantt chart** for process execution order
* Computes:

  * Waiting Time (WT)
  * Turnaround Time (TAT)
  * Response Time (RT)
* Calculates **average times** for performance analysis
* Clear, modular structure for readability and learning

---

## Code Highlights

* Clean modular functions: `fcfs()`, `sjf()`, `print_gantt()`, and `calculate_averages()`
* Uses `qsort()` for sorting by arrival time
* Avoids global variables — all memory dynamically allocated and properly freed
* Enhanced variable naming for readability and clarity

---

## Screenshots

You can find all visual outputs in the [`/screenshots`](./screenshots) directory:

* **sample_input.png** – console input prompt
* **fcfs_screenshot.png** – FCFS execution result
* **sjf_screenshot.png** – SJF execution result


