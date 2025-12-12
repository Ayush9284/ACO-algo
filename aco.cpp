
#include <bits/stdc++.h>
using namespace std;

/**
 * Edge structure representing a network connection between two nodes
 * Contains network quality metrics: latency, bandwidth, and packet loss
 */
struct Edge {
    int to;                    // Destination node ID
    double latency;           // Network latency in milliseconds
    double bandwidth;         // Available bandwidth in Mbps
    double loss;              // Packet loss percentage (0-100)
    
    /**
     * Calculate the cost of using this edge based on network metrics
     * Uses weighted combination of latency, inverse bandwidth, and loss
     * Lower cost = better edge quality
     */
    double cost() const {
        // Weight factors for different network metrics
        double alpha = 0.6;   // Weight for latency (higher = prioritize low latency)
        double beta = 0.3;    // Weight for bandwidth (higher = prioritize high bandwidth)
        double gamma = 0.1;   // Weight for packet loss (higher = avoid lossy connections)
        
        // Calculate composite cost: lower is better
        // Bandwidth is inverted (1/bandwidth) so higher bandwidth = lower cost
        return alpha * latency + beta * (1.0 / bandwidth) * 1000 + gamma * loss;
    }
};

/**
 * Ant structure representing a single ant in the colony
 * Each ant constructs a path from source to destination
 */
struct Ant {
    vector<int> path;         // Sequence of nodes visited by this ant
    double cost;              // Total cost of the path taken
    bool reachedDestination;  // Flag to track if ant reached the destination
    
    // Constructor to initialize ant properly
    Ant() : cost(0.0), reachedDestination(false) {}
};

int main() {
    int n, m;
    cout << "Enter number of nodes and edges: ";
    cin >> n >> m;
    
    // Input validation: ensure positive values
    if (n <= 0 || m <= 0) {
        cout << "Error: Number of nodes and edges must be positive!" << endl;
        return 1;
    }

    // Create adjacency list representation of the network graph
    vector<vector<Edge>> graph(n);
    cout << "Enter edges (u v latency bandwidth loss%):\n";
    
    for (int i = 0; i < m; i++) {
        int u, v; 
        double l, b, loss;
        cin >> u >> v >> l >> b >> loss;
        
        // Input validation for node indices and network metrics
        if (u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Error: Invalid node indices! Nodes must be between 0 and " << (n-1) << endl;
            return 1;
        }
        if (l < 0 || b <= 0 || loss < 0 || loss > 100) {
            cout << "Error: Invalid network metrics! Latency >= 0, Bandwidth > 0, Loss 0-100%" << endl;
            return 1;
        }
        
        // Add bidirectional edges (undirected graph)
        graph[u].push_back({v, l, b, loss});
        graph[v].push_back({u, l, b, loss});
    }

    int src, dest;
    cout << "Enter source and destination: ";
    cin >> src >> dest;
    
    // Validate source and destination nodes
    if (src < 0 || src >= n || dest < 0 || dest >= n) {
        cout << "Error: Invalid source or destination node!" << endl;
        return 1;
    }
    if (src == dest) {
        cout << "Source and destination are the same. Path cost: 0" << endl;
        return 0;
    }

    // ACO Algorithm Parameters
    const int numAnts = 20;        // Number of ants in the colony
    const int iterations = 60;     // Number of iterations to run the algorithm
    const double alpha = 1.0;      // Pheromone importance factor (higher = more pheromone influence)
    const double beta = 2.0;       // Heuristic importance factor (higher = more cost-based decisions)
    const double rho = 0.5;        // Pheromone evaporation rate (0-1, higher = faster evaporation)
    const double Q = 100.0;        // Pheromone deposit constant
    
    // Initialize pheromone matrix with small positive values
    // pheromone[i][j] represents pheromone level on edge from node i to node j
    vector<vector<double>> pheromone(n, vector<double>(n, 1.0));
    
    // Seed random number generator for reproducible results during testing
    srand(time(0));
    
    // Track the best solution found so far
    double bestCost = DBL_MAX;     // Use DBL_MAX instead of 1e9 for better precision
    vector<int> bestPath;
    int successfulAnts = 0;        // Counter for ants that reach destination

    // Main ACO algorithm loop
    for (int it = 0; it < iterations; it++) {
        vector<Ant> ants(numAnts);
        int iterationSuccessfulAnts = 0;

        // Each ant constructs a path from source to destination
        for (int k = 0; k < numAnts; k++) {
            vector<bool> visited(n, false);    // Track visited nodes to avoid cycles
            int current = src;                 // Start at source node
            ants[k].path.push_back(current);
            visited[current] = true;
            
            // Maximum path length to prevent infinite loops
            int maxPathLength = n * 2;
            int pathLength = 0;

            // Construct path until destination is reached or max length exceeded
            while (current != dest && pathLength < maxPathLength) {
                vector<double> prob;           // Probability of choosing each neighbor
                vector<int> nextNodes;         // Available unvisited neighbors
                double sumProb = 0.0;          // Sum of all probabilities for normalization

                // Calculate selection probabilities for all unvisited neighbors
                for (const auto &edge : graph[current]) {
                    if (!visited[edge.to]) {
                        // Pheromone level on this edge
                        double tau = pheromone[current][edge.to];
                        
                        // Heuristic information (inverse of cost - lower cost = higher attractiveness)
                        double edgeCost = edge.cost();
                        if (edgeCost <= 0) edgeCost = 0.001; // Prevent division by zero
                        double eta = 1.0 / edgeCost;
                        
                        // Combined probability using ACO formula: τ^α * η^β
                        double p = pow(tau, alpha) * pow(eta, beta);
                        
                        prob.push_back(p);
                        nextNodes.push_back(edge.to);
                        sumProb += p;
                    }
                }

                // Check for dead end (no unvisited neighbors)
                if (nextNodes.empty()) {
                    break; // Ant is stuck, terminate this ant's journey
                }

                // Roulette wheel selection based on calculated probabilities
                double r = ((double)rand() / RAND_MAX) * sumProb;
                double cumulative = 0.0;
                int next = nextNodes[0]; // Default to first option
                
                // Find the selected node using cumulative probability
                for (size_t i = 0; i < prob.size(); i++) {
                    cumulative += prob[i];
                    if (r <= cumulative) { 
                        next = nextNodes[i]; 
                        break; 
                    }
                }

                // Move ant to selected node and update cost
                ants[k].path.push_back(next);
                
                // Find the edge cost for the selected move
                for (const auto &e : graph[current]) {
                    if (e.to == next) {
                        ants[k].cost += e.cost();
                        break;
                    }
                }

                visited[next] = true;
                current = next;
                pathLength++;
            }

            // Check if ant successfully reached destination
            if (current == dest) {
                ants[k].reachedDestination = true;
                iterationSuccessfulAnts++;
                
                // Update global best solution if this path is better
                if (ants[k].cost < bestCost) {
                    bestCost = ants[k].cost;
                    bestPath = ants[k].path;
                }
            }
        }
        
        successfulAnts += iterationSuccessfulAnts;
        
        // Progress reporting every 10 iterations
        if ((it + 1) % 10 == 0) {
            cout << "Iteration " << (it + 1) << ": Best cost = " << bestCost 
                 << ", Successful ants this iteration = " << iterationSuccessfulAnts << endl;
        }

        // PHEROMONE UPDATE PHASE
        
        // Step 1: Pheromone evaporation (simulates pheromone decay over time)
        // Reduces all pheromone levels by factor (1-rho) to prevent stagnation
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                pheromone[i][j] *= (1.0 - rho);
                // Ensure minimum pheromone level to maintain exploration
                if (pheromone[i][j] < 0.01) {
                    pheromone[i][j] = 0.01;
                }
            }
        }

        // Step 2: Pheromone deposition by successful ants
        // Only ants that reached the destination deposit pheromones
        for (const auto &ant : ants) {
            // Skip ants that didn't reach destination or have invalid paths
            if (!ant.reachedDestination || ant.path.size() < 2 || ant.cost <= 0) {
                continue;
            }
            
            // Calculate pheromone amount to deposit (inversely proportional to path cost)
            double pheromoneAmount = Q / ant.cost;
            
            // Deposit pheromones on all edges used in this ant's path
            for (size_t i = 0; i < ant.path.size() - 1; i++) {
                int u = ant.path[i];
                int v = ant.path[i + 1];
                
                // Add pheromones to both directions (undirected graph)
                pheromone[u][v] += pheromoneAmount;
                pheromone[v][u] += pheromoneAmount;
            }
        }
    }

    // RESULTS OUTPUT
    cout << "\n" << string(50, '=') << endl;
    cout << "ACO ALGORITHM RESULTS" << endl;
    cout << string(50, '=') << endl;
    
    if (bestPath.empty()) {
        cout << "No path found from node " << src << " to node " << dest << endl;
        cout << "This could indicate:" << endl;
        cout << "- The graph is disconnected" << endl;
        cout << "- No ants successfully reached the destination" << endl;
        cout << "- Try increasing the number of iterations or ants" << endl;
    } else {
        cout << "Optimal Path Found: ";
        for (size_t i = 0; i < bestPath.size(); i++) {
            cout << bestPath[i];
            if (i < bestPath.size() - 1) cout << " -> ";
        }
        cout << endl;
        
        cout << "Path Length: " << bestPath.size() << " nodes" << endl;
        cout << "Total Network Cost: " << fixed << setprecision(2) << bestCost << endl;
        cout << "Success Rate: " << successfulAnts << "/" << (numAnts * iterations) 
             << " (" << (100.0 * successfulAnts) / (numAnts * iterations) << "%)" << endl;
        
        // Detailed path analysis
        cout << "\nDetailed Path Analysis:" << endl;
        double totalLatency = 0, minBandwidth = DBL_MAX, totalLoss = 0;
        
        for (size_t i = 0; i < bestPath.size() - 1; i++) {
            int u = bestPath[i], v = bestPath[i + 1];
            
            // Find the edge between u and v
            for (const auto &edge : graph[u]) {
                if (edge.to == v) {
                    cout << "  " << u << " -> " << v << ": "
                         << "Latency=" << edge.latency << "ms, "
                         << "Bandwidth=" << edge.bandwidth << "Mbps, "
                         << "Loss=" << edge.loss << "%, "
                         << "Cost=" << fixed << setprecision(2) << edge.cost() << endl;
                    
                    totalLatency += edge.latency;
                    minBandwidth = min(minBandwidth, edge.bandwidth);
                    totalLoss += edge.loss;
                    break;
                }
            }
        }
        
        cout << "\nPath Summary:" << endl;
        cout << "  Total Latency: " << totalLatency << " ms" << endl;
        cout << "  Bottleneck Bandwidth: " << minBandwidth << " Mbps" << endl;
        cout << "  Average Loss per Hop: " << fixed << setprecision(2) 
             << totalLoss / (bestPath.size() - 1) << "%" << endl;
    }
    
    cout << string(50, '=') << endl;
    return 0;
}