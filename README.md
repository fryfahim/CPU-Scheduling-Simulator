# ⚙️ Advanced CPU Scheduling Simulator

An interactive CPU scheduling simulator built with **C++** and **Dear ImGui** that visualizes and compares multiple scheduling algorithms used in operating systems. Features both a console-based and a GUI-based interface with Gantt chart visualization, performance metrics, and an algorithm comparison module.

> 📚 Developed for **CSE 323 – Operating Systems Design** at North South University.

---

## ✨ Features

- **7 Scheduling Algorithms** — FCFS, SJF, SRTF, Round Robin, Priority (Preemptive & Non-Preemptive), Multilevel Queue, and Multilevel Feedback Queue (MLFQ)
- **Gantt Chart Visualization** — Execution timeline for every algorithm, including per-queue charts for MLQ and MLFQ
- **Performance Metrics** — Completion time, waiting time, turnaround time, and response time per process plus averages
- **Algorithm Comparison Module** — Side-by-side comparison of all algorithms on the same dataset
- **Context Switching Simulation** — Realistic 1-unit overhead for preemptive algorithms (SRTF, RR, Priority Preemptive)
- **CPU Idle Time Modeling** — Idle periods are detected and reflected in Gantt charts
- **Aging Mechanism** — Priority Preemptive scheduling prevents starvation by boosting waiting process priority every 5 time units
- **Flexible Input** — Manual process entry or automatic random generation with user-defined constraints
- **Dual Interface** — Console-based CLI and graphical GUI built with Dear ImGui

---

## 🧠 Supported Algorithms

| Algorithm | Type | Details |
|-----------|------|---------|
| **FCFS** | Non-Preemptive | First Come First Serve |
| **SJF** | Non-Preemptive | Shortest Job First |
| **SRTF** | Preemptive | Shortest Remaining Time First (with context switching) |
| **Round Robin** | Preemptive | Configurable time quantum (with context switching) |
| **Priority (Non-Preemptive)** | Non-Preemptive | Lower value = higher priority |
| **Priority (Preemptive)** | Preemptive | With aging to prevent starvation |
| **Multilevel Queue (MLQ)** | Multi-Queue | Q1 (priority ≤ 2): RR (TQ=2), Q2 (priority 3–4): SJF, Q3 (priority ≥ 5): FCFS |
| **MLFQ** | Multi-Queue + Feedback | Dynamic demotion: Q1 → Q2 → Q3 based on execution behavior |

---

## 🏗️ Project Structure

```
├── process.h           # Process data structure definition
├── scheduler.h         # Scheduling function declarations
├── main.cpp            # Console-based entry point
├── global.cpp          # Shared global variables (time quantum, context switch)
├── compare.cpp         # Algorithm comparison module
├── fcfs.cpp            # FCFS implementation
├── sjf.cpp             # SJF implementation
├── srtf.cpp            # SRTF implementation
├── round_robin.cpp     # Round Robin implementation
├── priority.cpp        # Priority Scheduling (Preemptive & Non-Preemptive)
├── mlq.cpp             # Multilevel Queue implementation
├── mlfq.cpp            # Multilevel Feedback Queue implementation
└── gui_main.cpp        # Dear ImGui GUI entry point
```

---

## 🛠️ Tech Stack

- **Language:** C++
- **GUI Framework:** [Dear ImGui](https://github.com/ocornut/imgui)
- **Graphics Backend:** OpenGL + [GLFW](https://www.glfw.org/)
- **IDE:** Code::Blocks (or any C++ IDE/compiler)

---

## 🚀 Getting Started

### Prerequisites

- A C++ compiler with C++11 or later support (GCC, MinGW, MSVC, etc.)
- [GLFW](https://www.glfw.org/) library installed
- [Dear ImGui](https://github.com/ocornut/imgui) source files
- OpenGL development headers

### Build & Run (Console Version)

```bash
g++ -o scheduler main.cpp fcfs.cpp sjf.cpp srtf.cpp round_robin.cpp priority.cpp mlq.cpp mlfq.cpp compare.cpp global.cpp -std=c++11
./scheduler
```

### Build & Run (GUI Version)

```bash
g++ -o scheduler_gui gui_main.cpp fcfs.cpp sjf.cpp srtf.cpp round_robin.cpp priority.cpp mlq.cpp mlfq.cpp compare.cpp global.cpp \
    -I/path/to/imgui -I/path/to/glfw/include \
    imgui/*.cpp imgui/backends/imgui_impl_glfw.cpp imgui/backends/imgui_impl_opengl3.cpp \
    -lglfw -lGL -ldl -std=c++11
./scheduler_gui
```

> **Note:** Adjust include paths and library flags based on your system and IDE configuration.

---

## 📖 Usage

1. **Launch** the simulator (console or GUI version)
2. **Input processes** — Either enter process details manually (arrival time, burst time, priority) or auto-generate random processes
3. **Select an algorithm** — Choose from the available scheduling algorithms
4. **Set parameters** — Configure time quantum (for RR) and context switch overhead
5. **View results** — Examine the Gantt chart, per-process metrics table, and average statistics
6. **Compare algorithms** — Use the comparison module to evaluate all algorithms side-by-side on the same process set

---

## 📊 Performance Metrics

The simulator calculates and displays the following for each process:

| Metric | Description |
|--------|-------------|
| **Completion Time** | When the process finishes execution |
| **Turnaround Time** | Total time from arrival to completion |
| **Waiting Time** | Time spent waiting in the ready queue |
| **Response Time** | Time from arrival to first CPU allocation |

Average values are computed across all processes for easy comparison.

---

## 🔮 Future Improvements

- Real-time step-by-step animation of process execution
- Graphical bar-style Gantt charts (replacing text-based format)
- Multi-page GUI layout (separate input/output screens)
- Export results as CSV or image files
- Multi-core CPU simulation
- I/O burst simulation (CPU–I/O alternation)
- MLQ and MLFQ integration into the comparison module
- Improved aging support in MLFQ

---

## 👥 Authors

- **Ahmad Abdullah Sifat** 
- **MD. Fahim Hossain Khan** 

**Faculty Advisor:** Ms. Reeshoon Sayera [RSY]  
**Institution:** North South University  
**Course:** CSE 323 – Operating Systems Design

---

## 📄 License

This project is for academic purposes. Feel free to use and modify it for educational use.
