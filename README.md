# RailYard — Train Shunting & Automated Yard Planner

A C++ simulation and algorithmic planning engine for railway marshalling yards. Given an incoming sequence of numbered rail wagons on an arrival track (`A`), a bounded set of LIFO classification sidings (`S1..Sk`), an optional FIFO passing loop (`L`), and an outgoing departure track (`D`), the system computes valid, minimum-move shunting schedules to assemble trains in strict ascending order (`1..N`).

---

## Architecture & Core Components

The project is built in modern C++ without relying on standard container abstractions for core yard mechanics, implementing custom data structures and simulation logic:

| Component | Files | Description |
| :--- | :--- | :--- |
| **Yard Simulation Engine** | `Yard.h`, `Yard.cpp` | Models yard topology, enforces capacity and track-access rules (`MOVE_OK` validation), tracks wagon states, and verifies full train assembly. |
| **Custom Data Structures** | `WagonQueue.h/.cpp`, `WagonStack.h/.cpp`, `MoveList.h` | Implements FIFO queues for arrival (`A`) and loop (`L`) tracks, LIFO stacks for classification sidings (`S1..Sk`), and non-copyable move sequence logs. |
| **Command Dispatcher** | `Dispatcher.h`, `Dispatcher.cpp` | Parses scenario scripts (`yard`, `train`, `move`, `plan`, `greedy`, `rookie`) and executes interactive or batch yard operations. |
| **Shunting Planners** | `Planner.h`, `Planner.cpp` | Contains baseline (`planRookie`, `planGreedy`) and hybrid multi-strategy optimization algorithms (`planTrain`). |

---

## Planning Algorithms (`Planner.cpp`)

`planTrain` evaluates multiple domain-specific strategies on isolated yard simulations and selects the shortest verified move sequence:

1. **K-Way Recursive Bucket & Partition Sorter (`planLongHaulDivide`):**
   * Designed for high-capacity, multi-siding long-haul configurations ($N \le 1500$, $k \in \{3, 4, 5\}$).
   * Distributes incoming wagons across $k - 1$ sidings using range partitioning and recursively sorts sub-stacks into `D` via dynamic scratch-space partitioning, reducing move complexity from $O(N^2)$ to $O(N \log N)$ (~15,300 moves on 1,488-wagon benchmarks).
2. **Proactive Loop-Chaining & Urgent-Window Heuristic (`runFastStrategy`):**
   * Tailored for capacity-constrained main-line yards equipped with a passing loop (`L`).
   * Chains consecutive outgoing wagons (`next + 1` or `rear + 1`) directly onto `L` when available and protects sidings containing near-term target wagons (`next .. next + window`) from being buried.
3. **Multi-Parameter Racing & Plan Verification (`verifyPlan`):**
   * Evaluates 20+ heuristic parameter profiles alongside a `planGreedy` fallback and validates candidate plans step-by-step before committing to `MoveList`.

---

## Build & Usage

### Compilation
Compile the project using `make` or `g++`:

```bash
g++ -std=c++17 -O2 -Wall -Wextra *.cpp -o RailYard
