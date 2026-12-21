# 🛡️ NetRescue Analyzer

### Intelligent Network Analysis, Diagnosis & Resilience Simulator

**NetRescue Analyzer** is an educational network simulation application developed in C. It allows users to create, visualize, analyze, and simulate computer network topologies in a virtual environment.

By combining graph algorithms with interactive visualization, the application helps users understand network connectivity, routing, failures, and network resilience.

---

## 🎯 Project Objectives

The main objective is to provide an interactive environment where users can:

- Build and visualize virtual computer networks.
- Analyze network connectivity and topology.
- Calculate optimal paths between devices.
- Simulate equipment and connection failures.
- Automatically diagnose network problems.
- Find alternative paths to restore communication.
- Evaluate network resilience against potential failures.

## ✨ Main Features

The project is organized into ten complementary modules:

| # | Module | Description |
|---|---|---|
| 01 | **Network Builder** | Create, modify, and manage network topologies. |
| 02 | **Network Visualization** | Display devices and connections graphically. |
| 03 | **Network Analysis** | Analyze connectivity and identify isolated devices. |
| 04 | **Routing Engine** | Calculate minimum-cost paths between devices. |
| 05 | **Fault Simulation** | Simulate equipment and connection failures. |
| 06 | **Automatic Diagnosis** | Detect affected devices and interrupted communications. |
| 07 | **Network Recovery** | Find and propose alternative paths to restore communication. |
| 08 | **Predictive Network Intelligence** | Evaluate resilience and analyze hypothetical failure scenarios. |
| 09 | **Challenge Mode** | Solve interactive network troubleshooting challenges. |
| 10 | **Network History** | Keep track of important events during simulations. |

## 🧠 Algorithms & Computer Science Concepts

NetRescue Analyzer uses fundamental graph algorithms and data structures:

- **Graphs:** Represent network devices and connections.
- **BFS (Breadth-First Search):** Explore networks and analyze connectivity.
- **DFS (Depth-First Search):** Explore graph structures and identify connected components.
- **Dijkstra's Algorithm:** Find minimum-cost paths.
- **Linked Lists:** Represent network connections.
- **Queues:** Support graph traversal.
- **Dynamic Memory Allocation:** Manage network structures efficiently.

## 🛠️ Technologies

| Technology | Purpose |
|---|---|
| **C** | Core application and algorithms |
| **Raylib** | Graphical interface and visualization |
| **Git & GitHub** | Version control and collaboration |

## 🏗️ Project Architecture

The application follows a modular architecture organized into three main layers:

1. **Graphical Interface (Raylib)** — Handles menus, user interactions, network visualization, and results.
2. **Core Logic (C)** — Manages network operations, algorithms, routing, simulation, diagnosis, and recovery.
3. **Data Layer** — Manages graph structures, devices, connections, and memory allocation.

## 🌐 Project Scope

NetRescue Analyzer is designed as a **virtual educational simulator**.

It does not aim to:

- Capture real network packets.
- Control physical network equipment.
- Implement the complete TCP/IP protocol stack.
- Replace professional network monitoring tools.

All network communications and failures are simulated within a controlled virtual environment.

## 👥 Development Team

Developed as a university project by:

- **Bolbeba Hentati**
- **Mohamed Yassine Krichen**

## 🚧 Project Status

**Currently under development.**

The project is being developed progressively, starting with the core network representation and algorithms before integrating the graphical interface and advanced modules.

---

*NetRescue Analyzer — Explore networks. Understand failures. Build resilience.*
