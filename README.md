# 🛡️ NetRescue Analyser

### Network Simulation & Diagnostics

**NetRescue Analyser** is an educational console application written in C. It lets you build a virtual computer network, find paths between devices, simulate failures and diagnose their effect on connectivity.

The network is modelled as a **weighted undirected graph**: devices are vertices, connections are edges and latencies (in ms) are weights.

---

## ✨ Features

| Feature | What you can do |
|---|---|
| **Network builder** | Create a network, add and remove devices (router, switch, computer, server, printer), add, modify and remove connections. |
| **Network display** | View the device list, the connection list and the adjacency matrix. |
| **Pathfinding** | Test connectivity, find the path with the fewest hops (BFS) or the lowest latency (Dijkstra), and compare the two. |
| **Failure simulation** | Turn devices off, break cables, then restore them one by one or all at once. |
| **Diagnosis** | See which devices are reachable from a reference device, which cables have failed and an overall health score. |
| **Save and load** | Store the network in `network.txt` and reload it later. |
| **Demonstration network** | Load a ready-made seven-device network. |

## 🚀 Getting Started

You need a C99 compiler such as GCC. Run these commands from the repository root.

```bash
cd "01-CODE SOURCE"

# Using Make
make

# Or directly with GCC
gcc -std=c99 -Wall -Wextra -Iinclude src/*.c -o netrescue_fr
```

Then run `./netrescue_fr` (on Windows: `netrescue_fr.exe`).

A Windows executable is also provided in `03-EXECUTABLE/`.

The program saves to and loads from `network.txt` in the folder you run it from.

## 🧪 Quick Demo

1. Press `8` to load the demonstration network.
2. Press `5`, then `4`, and choose source `1` (Router1) and destination `5` (Server1).

| Algorithm | Path | Hops | Latency |
|---|---|---|---|
| BFS | Router1 → SwitchA → Server1 | 2 | 90 ms |
| Dijkstra | Router1 → SwitchB → SwitchC → Server1 | 3 | 20 ms |

The path with the fewest connections is not necessarily the fastest.

## 🧠 Implementation

- **Adjacency matrix** (20 × 20): `0` means no connection, a positive value is an active link, a negative value is a failed cable.
- **BFS**, using an array-based queue.
- **Dijkstra**, using linear selection of the closest vertex.
- **Path reconstruction** from a predecessor array, shared by both algorithms.
- **Input validation** with `fgets` and `strtol`, and validation of the save file when loading.

## ⚠️ Limitations

- Up to 20 devices per network.
- Command-line interface only.
- Device and network names cannot contain spaces.
- Everything is simulated: no real packets are captured and no physical equipment is controlled.

## 🔭 Future Work

- Graphical interface with Raylib.
- Suggested recovery paths and repairs after a failure.
- History of network events.
- DFS and connected components.
- Adjacency lists and dynamic memory, to remove the 20-device limit.

## 📁 Repository Structure

```text
01-CODE SOURCE/                             Modular C99 source (include/, src/, Makefile, network.txt)
02-DOCUMENTATION/                           User guide, code explanation, defence/demo guides & V2.0 spec HTML (French)
03-EXECUTABLE/                              Windows executable
04-PRESENTATION/                            Slides (HTML and PDF)
NetRescue_Analyser_Cahier_des_charges_V2.pdf  Current specification aligned with repo + V3.0 roadmap
NetRescue_Analyzer_Cahier_des_charge.pdf      Initial specification (V1.0, kept for archive)
```

## 👥 Authors

University project by:

- **Bolbeba Hentati**
- **Mohamed Yassin Krichen**
