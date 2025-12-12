# 🐜 Ant Colony Optimization (ACO) Algorithm

## Overview
This implementation solves the **Network Path Optimization Problem** using Ant Colony Optimization - a nature-inspired metaheuristic algorithm that mimics how ants find optimal paths between their colony and food sources.

## Problem Statement
Given a network graph with nodes and edges having multiple quality metrics (latency, bandwidth, packet loss), find the optimal path from source to destination that minimizes the overall network cost.

## Algorithm Explanation

### 🧠 Core Concept
ACO simulates ant behavior where:
- **Ants** explore different paths randomly
- **Pheromones** are deposited on good paths
- **Future ants** are attracted to paths with higher pheromone concentration
- **Evaporation** prevents the algorithm from getting stuck in local optima

### 📊 Network Cost Function
Each edge cost is calculated using a weighted combination:
```
Cost = α × latency + β × (1000/bandwidth) + γ × packet_loss
```
- `α = 0.6` (latency weight)
- `β = 0.3` (bandwidth weight) 
- `γ = 0.1` (packet loss weight)

### 🔄 Algorithm Steps

#### 1. Initialization
- Create pheromone matrix with initial values (1.0)
- Set algorithm parameters (ants=20, iterations=60)

#### 2. Path Construction (Each Iteration)
For each ant:
- Start at source node
- Choose next node using **probability formula**:
  ```
  P(i,j) = (τ^α × η^β) / Σ(τ^α × η^β)
  ```
  - `τ` = pheromone level
  - `η` = heuristic (1/edge_cost)
  - `α` = pheromone importance (1.0)
  - `β` = heuristic importance (2.0)

#### 3. Pheromone Update
- **Evaporation**: `τ = τ × (1-ρ)` where `ρ = 0.5`
- **Deposition**: Successful ants deposit `Q/path_cost` pheromones

## 🚀 Usage

### Compilation
```bash
g++ -o aco aco.cpp
```

### Input Format
```
6 8                    # nodes, edges
0 1 10 100 1.0        # u v latency bandwidth loss%
0 2 20 200 0.5
...
0 5                    # source destination
```### Ex
ample Run
```bash
./aco < input.txt
```

## 📈 Algorithm Parameters

| Parameter   | Value  | Description                  |
|-------------|--------|------------------------------|
| `numAnts`   |  20    | Number of ants per iteration |
| `iterations`|  60    | Total algorithm iterations   |
| `alpha (α)` |  1.0   | Pheromone importance factor  |
| `beta (β)`  |  2.0   | Heuristic importance factor  |
| `rho (ρ)`   |  0.5   | Pheromone evaporation rate   |
| `Q`         |  100.0 | Pheromone deposit constant   |

## 🎯 Key Features

### Smart Path Selection
- **Roulette Wheel Selection**: Probabilistic choice based on pheromone and heuristic
- **Cycle Prevention**: Visited nodes tracking prevents infinite loops
- **Dead-end Handling**: Graceful termination when no valid moves exist

### Robust Implementation
- **Input Validation**: Comprehensive error checking for all inputs
- **Numerical Stability**: Prevents division by zero and maintains minimum pheromone levels
- **Progress Tracking**: Real-time feedback every 10 iterations

### Detailed Output
- **Optimal Path**: Complete node sequence
- **Network Metrics**: Total latency, bottleneck bandwidth, average loss
- **Success Rate**: Percentage of ants reaching destination
- **Path Analysis**: Hop-by-hop breakdown of network costs

## 🔍 Understanding the Output

```
Optimal Path Found: 0 -> 2 -> 4 -> 5
Path Length: 4 nodes
Total Network Cost: 45.67
Success Rate: 847/1200 (70.58%)

Detailed Path Analysis:
  0 -> 2: Latency=20ms, Bandwidth=200Mbps, Loss=0.5%, Cost=21.00
  2 -> 4: Latency=10ms, Bandwidth=300Mbps, Loss=1.0%, Cost=13.33
  4 -> 5: Latency=15ms, Bandwidth=250Mbps, Loss=1.5%, Cost=16.35

Path Summary:
  Total Latency: 45 ms
  Bottleneck Bandwidth: 200 Mbps
  Average Loss per Hop: 1.00%
```

## 🧪 Test Case Analysis

The provided `input.txt` represents a 6-node network:
- **Nodes**: 0, 1, 2, 3, 4, 5
- **Edges**: 8 bidirectional connections
- **Goal**: Find optimal path from node 0 to node 5
- **Challenge**: Balance between latency, bandwidth, and packet loss

## ⚡ Competitive Programming Tips

### Time Complexity
- **Per Iteration**: O(numAnts × n²) for path construction
- **Total**: O(iterations × numAnts × n²)
- **Space**: O(n²) for pheromone matrix and adjacency list

### Optimization Strategies
1. **Parameter Tuning**: Adjust α, β, ρ based on problem characteristics
2. **Early Termination**: Stop if no improvement for several iterations
3. **Elite Ant Strategy**: Give extra pheromone to best solutions
4. **Local Search**: Improve ant solutions with 2-opt or similar

### When to Use ACO
- ✅ **Multi-objective optimization** (like network routing)
- ✅ **NP-hard problems** where exact solutions are impractical
- ✅ **Dynamic environments** where problem changes over time
- ❌ **Simple shortest path** (use Dijkstra instead)
- ❌ **Very small graphs** (brute force might be faster)

## 🐛 Common Pitfalls

1. **Premature Convergence**: Too high α or too low ρ
2. **Slow Convergence**: Too low α or too high ρ  
3. **Memory Issues**: Large graphs need sparse representations
4. **Stagnation**: Add random restarts or mutation operators

## 🎓 Educational Value

This implementation demonstrates:
- **Metaheuristic Design**: Balance between exploration and exploitation
- **Probabilistic Algorithms**: Randomized decision making
- **Multi-criteria Optimization**: Handling conflicting objectives
- **Nature-inspired Computing**: Swarm intelligence principles

Perfect for understanding how biological systems inspire algorithmic solutions to complex optimization problems!