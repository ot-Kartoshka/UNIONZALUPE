#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono> 
#include <random> 

using namespace std;

struct Edge {
    int u, v;
    int weight;

    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};


class UnionFindTable {
private:
    vector<int> id; 
    int count;      

public:
    UnionFindTable(int n) {
        count = n;
        id.resize(n);
        for (int i = 0; i < n; i++) {
            id[i] = i; 
        }
    }

    int getCount() const {
        return count;
    }

    int find(int p) {
        return id[p];
    }

    bool connected(int p, int q) {
        return find(p) == find(q);
    }

    void unite(int p, int q) {
        int pID = find(p);
        int qID = find(q);

        if (pID == qID) return;

        for (int i = 0; i < id.size(); i++) {
            if (id[i] == pID) {
                id[i] = qID;
            }
        }
        count--;
    }
};

long long runKruskal(int n, vector<Edge>& edges, vector<Edge>& mst) {
    sort(edges.begin(), edges.end());

    UnionFindTable uf(n);
    mst.clear();

    auto start = chrono::high_resolution_clock::now();

    for (const auto& edge : edges) {
        if (!uf.connected(edge.u, edge.v)) {
            uf.unite(edge.u, edge.v); 
            mst.push_back(edge);
        }
    }

    auto end = chrono::high_resolution_clock::now();

    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

vector<Edge> generateGraph(int n, int edgeCount) {
    vector<Edge> edges;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distVertex(0, n - 1);
    uniform_int_distribution<> distWeight(1, 100);

    for (int i = 0; i < edgeCount; ++i) {
        edges.push_back({ distVertex(gen), distVertex(gen), distWeight(gen) });
    }
    return edges;
}

int main() {
    vector<int> vertexCounts = { 100, 500, 1000, 2000, 5000 };

    cout << "Vertices\tEdges\t\tTime (microseconds)\tMST Weight\n";
    cout << "------------------------------------------------------------------\n";

    for (int V : vertexCounts) {
        int E = V * 5;
        vector<Edge> edges = generateGraph(V, E);
        vector<Edge> mst;

        long long duration = runKruskal(V, edges, mst);

        long long mstWeight = 0;
        for (auto& e : mst) mstWeight += e.weight;

        cout << V << "\t\t" << E << "\t\t" << duration << "\t\t\t" << mstWeight << endl;
    }

    return 0;
}