#include <iostream>
#include <algorithm>
#include <string>
#include <limits.h>
using namespace std;

// ---------------- STRUCTURES ----------------
struct Edge {
    int u, v, w;
};

struct Crop {
    string name;
    double profit;
    double water;
    double ratio;
};

// ---------------- DISJOINT SET (for Kruskal) ----------------
int parent[100];

// Find function with path compression
int find(int x) {
    // If node is its own parent, it's a root
    if (parent[x] == x)
        return x;
    // Path compression: directly link to root for efficiency
    return parent[x] = find(parent[x]);
}

void unionSets(int a, int b) {
    a = find(a);
    b = find(b);
    if (a != b)
        parent[b] = a;
}

// ---------------- MERGE SORT (for Knapsack) ----------------
void merge(Crop arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Crop L[10], R[10];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].ratio > R[j].ratio)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(Crop arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// ---------------- KRUSKAL'S ALGORITHM ----------------
void kruskal(int n, Edge edges[], int e) {
    for (int i = 0; i < n; i++)
        parent[i] = i;

    sort(edges, edges + e, [](Edge a, Edge b) { return a.w < b.w; });

    int totalCost = 0, pipeCount = 0;

    cout << "\n🌿 Minimum Cost Pipeline Layout (MST):\n";
    cout << "Edge\tCost\n";

    for (int i = 0; i < e; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        if (find(u) != find(v)) {
            cout << u + 1 << " - " << v + 1 << "\t" << w << endl;
            totalCost += w;
            pipeCount++;
            unionSets(u, v);
        }
    }

    cout << "\n✅ Total Minimum Cost = " << totalCost;
    cout << "\n🔧 Total Pipes Required = " << pipeCount << endl;
}

// ---------------- SIMPLE DIJKSTRA (with paths) ----------------
void dijkstra(int n, int graph[10][10], int src) {
    int dist[10], visited[10], prev[10];
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
        prev[i] = -1;
    }
    dist[src] = 0;

    for (int i = 0; i < n - 1; i++) {
        int u = -1;
        for (int j = 0; j < n; j++)
            if (!visited[j] && (u == -1 || dist[j] < dist[u]))
                u = j;

        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (graph[u][v] && !visited[v] && dist[v] > dist[u] + graph[u][v]) {
                dist[v] = dist[u] + graph[u][v];
                prev[v] = u;
            }
        }
    }

    cout << "\n🚜 Shortest Distance from Source Field:\n";
    for (int i = 0; i < n; i++) {
        cout << "Field " << i + 1 << " : " << dist[i] << " (Path: ";
        if (dist[i] == INT_MAX) {
            cout << "No path)\n";
            continue;
        }
        int path[10], count = 0;
        for (int v = i; v != -1; v = prev[v])
            path[count++] = v;
        for (int j = count - 1; j >= 0; j--) {
            cout << path[j] + 1;
            if (j > 0) cout << " -> ";
        }
        cout << ")\n";
    }
}

// ---------------- FRACTIONAL KNAPSACK ----------------
void fractionalKnapsack(Crop crops[], int m, double totalWater) {
    for (int i = 0; i < m; i++)
        crops[i].ratio = crops[i].profit / crops[i].water;

    mergeSort(crops, 0, m - 1);

    double remaining = totalWater, totalProfit = 0, totalPossible = 0;
    for (int i = 0; i < m; i++)
        totalPossible += crops[i].profit;

    cout << "\n💧 Optimal Water Allocation:\n";
    cout << "Crop\tProfit\tWater\tFraction\n";

    for (int i = 0; i < m; i++) {
        if (remaining == 0) break;
        if (crops[i].water <= remaining) {
            cout << crops[i].name << "\t" << crops[i].profit << "     " << crops[i].water << "     ";
            totalProfit += crops[i].profit;
            remaining -= crops[i].water;
        } else {
            double frac = remaining / crops[i].water;
            cout << crops[i].name << "\t" << crops[i].profit * frac << "     " << remaining << "     " << frac << endl;
            totalProfit += crops[i].profit * frac;
            remaining = 0;
        }
    }

    double percent = (totalProfit / totalPossible) * 100;
    cout << "\n🌾 Total Profit Gained = " << totalProfit;
    cout << "\n📈 Profit Efficiency = " << percent << "%\n";
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    int n;
    cout << "\n🌾 SMART FARM IRRIGATION SYSTEM 🌾\n";
    cout << "---------------------------------\n";
    cout << "Enter number of fields: ";
    cin >> n;

    int graph[10][10];
    cout << "Enter adjacency matrix (0 if no connection):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];

    // Fix matrix to be undirected (take minimum)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j] != graph[j][i]) {
                if (graph[i][j] == 0) graph[i][j] = graph[j][i];
                else if (graph[j][i] == 0) graph[j][i] = graph[i][j];
                else {
                    int cost = min(graph[i][j], graph[j][i]);
                    graph[i][j] = graph[j][i] = cost;
                }
            }
        }
    }

    int choice;
    do {
        cout << "\nChoose Operation:\n";
        cout << "1. Minimize Pipeline Cost (Kruskal)\n";
        cout << "2. WANT EFFICENCY OVER MINIMUM COST (Dijkstra)\n";
        cout << "3. Optimize Water for Crops (Knapsack)\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            // Create edge list
            Edge edges[100];
            int e = 0;
            for (int i = 0; i < n; i++) {
                for (int j = i + 1; j < n; j++) {
                    if (graph[i][j] != 0) {
                        edges[e++] = {i, j, graph[i][j]};
                    }
                }
            }
            kruskal(n, edges, e);
        } 
        else if (choice == 2) {
            int src;
            cout << "Enter source field (1 to n): ";
            cin >> src;
            dijkstra(n, graph, src - 1);
        } 
        else if (choice == 3) {
            double totalWater;
            cout << "Enter total water available (L): ";
            cin >> totalWater;

            int m;
            cout << "Enter number of crops: ";
            cin >> m;

            Crop crops[10];
            for (int i = 0; i < m; i++) {
                cout << "\nEnter Crop Name, Profit (₹), and Water Requirement (L): ";
                cin >> crops[i].name >> crops[i].profit >> crops[i].water;
            }

            fractionalKnapsack(crops, m, totalWater);
        } 
        else if (choice == 4) {
            cout << "✅ System Execution Complete. Exiting...\n";
            break;
        } 
        else {
            cout << "Invalid choice!\n";
        }

        cout << "\nDo you want to continue? (1 = Yes / 0 = No): ";
        cin >> choice;

    } while (choice == 1);

    return 0;
}
