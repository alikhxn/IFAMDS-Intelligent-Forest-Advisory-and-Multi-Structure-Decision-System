# 🌲 IFAMDS: Intelligent Forest Advisory and Multi-Structure Decision System

An academic Data Structures & Algorithms (DSA) project implementing a real-time, fault-tolerant environmental monitoring, decision-making, and emergency routing system for large-scale forest ecosystems. 

Developed entirely in C++, **IFAMDS** serves as an intelligent supervisory engine that processes streams of environmental telemetry, schedules corrective actions, classifies hazard levels using tree structures, plans evacuation routes across graphs, and monitors system performance for bottleneck prevention.


## 📌 Project Overview & Architecture
IFAMDS is organized into **8 highly decoupled departments (subsystems)** that work in unison to protect a simulated forest consisting of `10 core zones` organized in a `5 × 5 spatial grid`. The architecture is fully modular, mapping specialized data structures to complex real-world operations such as spatial cell interpolation, retroactive history correction, priority task scheduling, multi-factor risk calculation, graph traversals for fire spread modeling, and collision-resistant hashing.

```
                   +---------------------------------------+
                   |       D1: Environmental Ingestion     |
                   |      (1D/2D Static/Dynamic Arrays)    |
                   +-------------------+-------------------+
                                       | [Raw Stream]
                                       v
                   +-------------------+-------------------+
                   |          D2: Event Memory             |
                   |      (Singly, Doubly, Circular LL)    |
                   +-------------------+-------------------+
                                       | [State & Events]
                                       v
                   +-------------------+-------------------+
                   |       D3: Execution & Checkpoint      |
                   |          (Array-Based Stack)          |
                   +-------------------+-------------------+
                                       | [Inconsistency Checks]
                                       v
                   +-------------------+-------------------+
                   |         D4: Task Scheduler            |
                   |      (Circular FIFO & Priority Q)     |
                   +-------------------+-------------------+
                                       | [Operations Queue]
                                       v
                   +-------------------+-------------------+
                   |      D5: Decision Intelligence        |
                   |      (12 Binary Search Trees)         |
                   +-------------------+-------------------+
                                       | [Risk Level & Escalation]
                                       v
                   +-------------------+-------------------+
                   |         D6: Spatial Routing           |
                   |       (Adjacency List/Matrix)         |
                   +-------------------+-------------------+
                                       | [Safest Path & BFS Spread]
                                       v
                   +-------------------+-------------------+
                   |         D7: Hash Indexing             |
                   |      (Separate Chaining & Cache)      |
                   +-------------------+-------------------+
                                       | [O(1) Access Layer]
                                       v
                   +-------------------+-------------------+
                   |       D8: Performance Monitor         |
                   |       (System Load & Latency)         |
                   +---------------------------------------+
```

---

## 📂 Subsystems Breakdown (The 8 Departments)

| Subsystem / Department | Core Purpose & Operations | Implemented Data Structures | Algorithms & Techniques | Time Complexity | Space Complexity |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **D1: Environmental Data** | Baseline mapping, sensor data ingestion, noise validation, and missing data estimation. | 1D Static Arrays, 2D Dynamic Time Series Matrix, 2D Spatial Grid | Neighborhood Spatial Interpolation, Threshold Anomaly Filtering | Ingestion: $\mathcal{O}(1)$<br>Interpolate: $\mathcal{O}(1)$<br>Filter: $\mathcal{O}(N)$ | $\mathcal{O}(\text{Zones} \times \text{History})$ |
| **D2: Event Memory** | Multi-tier history logging, forward/backward correction loops, and multi-mode scanning. | Singly Linked Lists (L1-L3), Doubly Linked Lists (L4-L6), Circular Linked Lists (L7-L10) | Double-Ended Retroactive Correction, Multi-Loop Circular Scanning | Store: $\mathcal{O}(1)$<br>Correction Traverse: $\mathcal{O}(N)$ | $\mathcal{O}(\text{Events})$ |
| **D3: Execution Control** | Checkpoint logging, state rollbacks, and recovery of system invariants on mismatch. | Array-Based Stack (`SystemState` records), Execution History Array | Checkpoint Rollback, System Inconsistency Checking & Correction | Save: $\mathcal{O}(1)$<br>Rollback: $\mathcal{O}(1)$<br>Validate: $\mathcal{O}(Z)$ | $\mathcal{O}(\text{Checkpoints})$ |
| **D4: Task Scheduling** | Priority-aware task queuing, dispatching, and dynamic engine load balancing. | Circular Queues (Routine, Surveillance, Multi-Factor), Priority Queue (Emergency) | Sorted Sorted-Insertion (`O(N)`), Dispatcher Preemption, Queue Load Balancing | Normal Enq/Deq: $\mathcal{O}(1)$<br>Emerg Enq: $\mathcal{O}(N)$ | $\mathcal{O}(\text{Max Queue Capacity})$ |
| **D5: Decision System** | Multi-factor risk calculation, hierarchal zone categorization, and resource allocation. | 12 Binary Search Trees (Structural, Resource, Incident, and Decision classes) | BST Insertion/Search, Tree Height Computations, Multi-Factor Risk Weighting | Tree Search/Insert: $\mathcal{O}(\log N)$ avg<br>Decision: $\mathcal{O}(h)$ | $\mathcal{O}(\text{Tree Nodes})$ |
| **D6: Spatial Routing** | Forest topography mapping, fire spread simulations, and safest evacuation routing. | Adjacency List Graph (G1), Adjacency Matrix Graph (G2), Boolean Blocked Grid | Breadth-First Search (BFS), Depth-First Search (DFS), Greedy Safest Path, Fire-Cost Updates | Edge Setup: $\mathcal{O}(1)$<br>BFS/DFS: $\mathcal{O}(V + E)$<br>Safe Path: $\mathcal{O}(V^2)$ | $\mathcal{O}(V^2 + E)$ |
| **D7: Hash Indexing** | Sub-millisecond lookup index for zone attributes and active cache buffer. | Hash Table of Struct Entries, Collision-Chain Nodes (Singly LL), Frequency Cache Array | Prime-Modulo Hashing ($Key \pmod{23}$), Chaining Collision Resolution, Cache Promotion | Insert/Search: $\mathcal{O}(1)$ avg<br>Chaining: $\mathcal{O}(k)$<br>Cache Update: $\mathcal{O}(C)$ | $\mathcal{O}(\text{Table Size} + \text{Chains})$ |
| **D8: System Monitor** | Subsystem load telemetry, processing latency monitoring, and bottleneck optimization. | Struct Arrays (`ModuleMetrics`), Overall System Health Register | Telemetry updates, Bottleneck detection thresholds, Module load shifting | Ingestion: $\mathcal{O}(1)$<br>Bottleneck check: $\mathcal{O}(M)$ | $\mathcal{O}(\text{Modules})$ |

---

## 🛠️ Detailed Subsystem Walkthrough

### 📡 Department 1: Environmental Data Acquisition
D1 acts as the boundary gateway of the system, acquiring environmental metrics (Temperature, Humidity, Smoke Level, Wind Speed).
* **Static Baseline Array (A1):** Holds standard reference parameters representing normal forest state.
* **Dynamic Sensor Stream Matrix (A2):** Stores real-time chronological history readings for each zone.
* **Forest Grid Matrix (A3 & A4):** Maps spatial configurations of zones in a 2D coordinate space.
* **Key Algorithmic Flow (Spatial Interpolation):**
  When a sensor in a grid coordinate $(r, c)$ reports corrupt data or fails, D1 dynamically reconstructs the reading by calculating the average values of the neighboring active sensors:
  $$\text{Value}_{(r, c)} = \frac{\sum \text{ActiveNeighbors}(r, c)}{\text{Count}}$$
* **Noise Filter:** Assures that consecutive readings do not exceed standard delta boundaries (`NOISE_DELTA = 15.0`), filtering out high-frequency sensor noise.

### 🧠 Department 2: Event Memory and Temporal Layer
D2 implements a multi-layered event logging architecture categorized by node linkage types:
* **Singly Linked Streams (L1–L3):** Separates events by semantic type: *Raw Sensor Feed (L1)*, *Verified Clean Feed (L2)*, and *Filtered Anomalies (L3)*.
* **Doubly Linked Chains (L4–L6):** Focuses on bilateral traversal:
  * *Forward Correction Chain (L4):* Automatically cascades modifications forward when a past event is adjusted.
  * *Backward Correction Chain (L5):* Allows retroactively tracing history backward to update ancient readings.
  * *State Sync Chain (L6):* Keeps consecutive temporal states synchronized.
* **Circular Loops (L7–L10):** Dedicated circular structures that execute infinite cycling tasks:
  * *Local Zone Monitoring Loop (L7)*
  * *System-Wide Scanning Loop (L8)*
  * *High-Frequency Emergency Sweep (L9)*
  * *Sanity/Stability Assessment Loop (L10)*

### 🛡️ Department 3: Execution Control & Reasoning
D3 provides system-wide fault tolerance, transactions, and state checkpointing using a manual **array-based LIFO Stack**.
* **Checkpoints:** At the start of any complex scenario or critical event, a copy of the `SystemState` (temperatures, smoke levels, alerts of all 10 zones) is pushed to the stack.
* **Rollback:** If D3's diagnostic checker detects an invalid combination (e.g., severe fire metrics with a `SAFE` alert level), it pops the last stable checkpoint and restores the entire system state back to that timestamp.
* **Inconsistency Engine:** Uses logical rules to scan for discrepancies and executes automatic recovery procedures.

### 📅 Department 4: Task Scheduling & Priority Engine
D4 manages operational tasks, prioritizing safety-critical events over standard routine checks using standard and sorted structures.
* **Circular FIFO Queues:** Processes standard tasks in order of ingestion:
  * *Routine Monitoring Queue (Q1)*
  * *Continuous Surveillance Queue (Q2)*
  * *Multi-Factor Decision Queue (Q4)*
* **Emergency Response Queue (Q3):** A priority queue structured using an sorted-insertion array. Tasks with `CRITICAL` priority are sorted at the front of the queue, ensuring they are executed before `HIGH`, `NORMAL`, or `LOW` tasks.
* **Preemptive Escalation:** If a routine monitoring task in Q1 suddenly registers an anomaly, D4 scans the circular queue, extracts the task, elevates its priority status, and enqueues it directly into the Q3 Emergency Queue.
* **Load Balancing:** If Q2 (Surveillance) exceeds capacity, the scheduler automatically offloads tasks to Q4 to prevent module starvation.

### 🌳 Department 5: Decision Intelligence Layer
D5 is the analytical core, featuring **12 specialized Binary Search Tree (BST)** instances to handle complex hierarchy and multi-factor decisions:
* **Structural Trees (T1-T3):** Manage geographical sub-zone nesting and terrain hazard classification.
* **Resource Trees (T4-T6):** Monitor localized resources like water volume and firefighting equipment.
* **Incident Trees (T7-T9):** Categorize fires, wildlife migrations, and human intrusions.
* **Decision Trees (T10-T12):** Manage local, regional, and global emergency declarations.
* **Multi-Factor Risk Assessment:** Employs a weighted numerical formula to calculate hazard scores:
  $$\text{RiskScore} = (0.5 \times \text{FireLevel}) + (0.3 \times \text{SmokeLevel}) - 0.2 \times \left(\frac{\text{Humidity}}{100}\right)$$
* BST traversals (*In-order, Pre-order, Post-order*) are utilized to print and audit nodes matching risk criteria.

### 🕸️ Department 6: Spatial Connectivity & Routing
D6 views the forest as a topological graph, utilizing two primary representations:
* **Adjacency List (G1):** Space-efficient representation optimal for exploring sparse pathways and connections.
* **Adjacency Matrix (G2):** Fast constant-time query matrix representing spatial distances between zones.
* **Graph Traversals:**
  * **BFS (Breadth-First Search):** Models fire propagation, scanning adjacent zones tier-by-tier to predict cascading outbreaks.
  * **DFS (Depth-First Search):** Explores deep single paths to test alternative evacuation routing options.
* **Fire-Aware Dynamic Routing:** Edge weights are updated dynamically based on real-time risk scores:
  $$\text{EdgeWeight} = \text{BaseDistance} \times (1.0 + \text{ZoneFireLevel})$$
  A greedy safest path algorithm searches for the minimum-risk path from a source zone to a safe extraction boundary.

### 🔑 Department 7: Hash-Based Indexing Layer
D7 provides sub-millisecond, high-throughput access to zone conditions, bypassing expensive tree and graph traversals.
* **Primary Index Table (H1):** An array-based hash table using the prime modulus hash function:
  $$Hash(Key) = Key \pmod{23}$$
* **Separate Chaining (H2):** Resolves hash collisions by maintaining a singly linked list at each table slot.
* **Fast Retrieval Cache (H3):** A cache buffer that tracks frequently queried zones. When a zone is searched, its `accessCount` increases, dynamically promoting it into the primary cache array for subsequent $\mathcal{O}(1)$ fetches.

### 📊 Department 8: System Monitoring
D8 represents the telemetry module, analyzing the metrics of all departments to detect processing delays or queue bottlenecks.
* **Telemetry Collection:** Monitors active queue elements, memory latency, and execution overhead.
* **Bottleneck Mitigation:** Identifies overloaded modules (e.g., queues nearing maximum capacity) and triggers mitigation procedures, such as lowering non-critical polling frequencies and pausing low-priority threads.

---

## 🎭 Simulation Scenarios
To demonstrate the coordination between all 8 departments, the project includes **5 pre-configured diagnostic scenarios** and a **Full System Simulation**:

1. **Scenario 1: Cascading Fire & Resource Conflict**
   * *Trigger:* Fire breaks out in Zone 3 and spreads toward adjacent zones.
   * *Flow:* D1 ingests anomalies $\rightarrow$ D2 logs events $\rightarrow$ D6 runs BFS to model the fire spread $\rightarrow$ D4 enqueues emergency response tasks $\rightarrow$ D5 calculates risk trees and dispatches available water trucks.
2. **Scenario 2: Sensor Failure & Reconstruction**
   * *Trigger:* Zone 2 sensors start reporting highly corrupted/impossible values.
   * *Flow:* D1 identifies noise $\rightarrow$ marks the sensor as failed $\rightarrow$ performs **Spatial Interpolation** from adjacent cells $\rightarrow$ D2 executes a **Backward Correction** on event histories $\rightarrow$ D3 triggers a state rollback to clean checkpoints.
3. **Scenario 3: Multi-Factor Anomaly Escalation**
   * *Trigger:* Dynamic occurrences of a temperature spike, wildlife disruption, and human intrusion.
   * *Flow:* D4 registers multi-factor tasks $\rightarrow$ D5 computes weighted risk scores $\rightarrow$ triggers a regional escalation $\rightarrow$ D4 dynamically elevates tasks into the Critical Emergency Queue.
4. **Scenario 4: System Overload & Load Redistribution**
   * *Trigger:* Ingesting a massive flood of environmental telemetry simultaneously.
   * *Flow:* D8 detects queue bottleneck $\rightarrow$ D4 pauses routine processing $\rightarrow$ runs load balancing, offloading surveillance tasks to underutilized queues $\rightarrow$ resumes operations after system optimization.
5. **Scenario 5: Global Multi-Zone Emergency**
   * *Trigger:* Severe multi-zone ecological disaster.
   * *Flow:* D2 fires emergency sweeps $\rightarrow$ D5 declares a global emergency $\rightarrow$ D3 checks state integrity $\rightarrow$ D6 updates path edge weights with fire levels and computes the **safest evacuation route** out of the forest grid.

---

## 🚀 Compilation & Running Instructions

### Prerequisites
Make sure you have a C++ compiler installed that supports **C++11** or higher (e.g., `g++` or `clang++`).

### Directory Structure
Ensure your directory structure resembles the following:
```
DSA PROJECT_3/
└── DSA PROJECT/
    ├── src/
    │   ├── core/
    │   │   ├── main.cpp
    │   │   ├── menu.cpp
    │   │   ├── menu.h
    │   │   ├── scenarios.cpp
    │   │   └── types.h
    │   ├── D1_EnvData/
    │   ├── D2_EventMemory/
    │   ├── D3_ExecutionControl/
    │   ├── D4_TaskScheduling/
    │   ├── D5_Decision/
    │   ├── D6_Routing/
    │   ├── D7_Indexing/
    │   └── D8_Monitoring/
    └── README.md
```

### Compiling via terminal

Navigate to the project root directory containing the `src` folder, and compile all files:

```bash
g++ -std=c++11 src/core/main.cpp src/core/menu.cpp src/core/scenarios.cpp src/D1_EnvData/EnvAcquisition.cpp src/D2_EventMemory/EventMemory.cpp src/D3_ExecutionControl/ExecControl.cpp src/D4_TaskScheduling/TaskScheduling.cpp src/D5_Decision/DecisionTree.cpp src/D6_Routing/SpatialRouting.cpp src/D7_Indexing/HashIndexing.cpp src/D8_Monitoring/SystemMonitor.cpp -o dsa_project
```

### Executing the application

```bash
# On Windows
.\dsa_project.exe

# On macOS / Linux
./dsa_project
```

---

## 🕹️ CLI Navigation Guide
Upon launching the system, an interactive CLI menu is presented. You can manually navigate or run automated test sequences:
* **Option 1:** Add, view, or compare live sensor feeds with static baselines.
* **Option 2:** Display the 2D forest grid matrix and time-series history arrays.
* **Option 3:** Manage event history, trigger retroactive forward/backward corrections, or execute circular monitoring loops.
* **Option 4:** Run manual fire threshold checks or trigger graph-based BFS spread simulations.
* **Option 5:** Schedule, elevate, or pause routine/surveillance/emergency tasks.
* **Option 6:** Query BST risk trees and allocate firefighting units.
* **Option 7:** Render graph structures, run BFS/DFS, and compute safest routes.
* **Option 8:** Inspect the prime-modulo hash table, collision chains, and cached entries.
* **Option 9:** Audit subsystem telemetry and execute performance load-shifting.
* **Option 10:** Run pre-configured scenarios individually or choose **10.6** to execute the complete automated end-to-end simulation.

---

