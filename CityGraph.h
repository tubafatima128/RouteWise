#pragma once
#include "DataStructures.h"

class IntQueue {
    int* data;
    int frontIndex, rearIndex, count, capacity;
    void grow() {
        int newCapacity = capacity * 2;
        int* temp = new int[newCapacity];
        for (int i = 0; i < count; i++) temp[i] = data[(frontIndex + i) % capacity];
        delete[] data;
        data = temp;
        capacity = newCapacity;
        frontIndex = 0;
        rearIndex = count;
    }
public:
    IntQueue() : frontIndex(0), rearIndex(0), count(0), capacity(30) { data = new int[capacity]; }
    ~IntQueue() { delete[] data; }
    bool empty() const { return count == 0; }
    void push(int value) {
        if (count == capacity) grow();
        data[rearIndex] = value;
        rearIndex = (rearIndex + 1) % capacity;
        count++;
    }
    int pop() {
        if (empty()) return -1;
        int value = data[frontIndex];
        frontIndex = (frontIndex + 1) % capacity;
        count--;
        return value;
    }
};

class IntStack {
    int* data;
    int topIndex, capacity;
    void grow() {
        int newCapacity = capacity * 2;
        int* temp = new int[newCapacity];
        for (int i = 0; i <= topIndex; i++) temp[i] = data[i];
        delete[] data;
        data = temp;
        capacity = newCapacity;
    }
public:
    IntStack() : topIndex(-1), capacity(30) { data = new int[capacity]; }
    ~IntStack() { delete[] data; }
    bool empty() const { return topIndex == -1; }
    void push(int value) { if (topIndex + 1 == capacity) grow(); data[++topIndex] = value; }
    int pop() { return empty() ? -1 : data[topIndex--]; }
};

class CityGraph {
    static const int MAX = 30;
    string names[MAX];
    int size;
    Edge* adj[MAX];
    int matrix[MAX][MAX];

    int findLocation(string name) {
        for (int i = 0; i < size; i++)
            if (names[i] == name) return i;
        return -1;
    }
public:
    CityGraph() {
        size = 0;
        for (int i = 0; i < MAX; i++) {
            adj[i] = NULL;
            for (int j = 0; j < MAX; j++) matrix[i][j] = 0;
        }
        addLocation("Warehouse");
        addLocation("City Center");
        addLocation("University");
        addLocation("Hospital");
        addLocation("Airport");
        addLocation("Railway Station");
        addLocation("Industrial Area");
        addLocation("Residential Area");
        addRoad("Warehouse", "City Center", 4);
        addRoad("City Center", "University", 5);
        addRoad("University", "Airport", 9);
        addRoad("City Center", "Hospital", 3);
        addRoad("Hospital", "Airport", 12);
        addRoad("Warehouse", "Railway Station", 7);
        addRoad("Railway Station", "Industrial Area", 6);
        addRoad("Industrial Area", "Airport", 8);
        addRoad("University", "Residential Area", 4);
        addRoad("Residential Area", "Hospital", 5);
    }
    ~CityGraph() {
        for (int i = 0; i < size; i++) {
            Edge* p = adj[i];
            while (p != NULL) {
                Edge* t = p;
                p = p->next;
                delete t;
            }
        }
    }
    bool addLocation(string name) {
        if (name.empty() || size == MAX || findLocation(name) != -1) return false;
        names[size] = name;
        adj[size] = NULL;
        size++;
        return true;
    }
    bool addRoad(string a, string b, int w) {
        int x = findLocation(a), y = findLocation(b);
        if (x == -1 || y == -1 || x == y || w <= 0) return false;
        Edge* p = adj[x];
        while (p != NULL) {
            if (p->to == y) return false;
            p = p->next;
        }
        Edge* e1 = new Edge;
        e1->to = y; e1->weight = w; e1->next = adj[x]; adj[x] = e1;
        Edge* e2 = new Edge;
        e2->to = x; e2->weight = w; e2->next = adj[y]; adj[y] = e2;
        matrix[x][y] = matrix[y][x] = w;
        return true;
    }
    void display() {
        cout << "\nAdjacency List:\n";
        for (int i = 0; i < size; i++) {
            cout << names[i] << " -> ";
            Edge* p = adj[i];
            while (p != NULL) {
                cout << names[p->to] << "(" << p->weight << ") ";
                p = p->next;
            }
            cout << endl;
        }
        cout << "\nAdjacency Matrix:\n     ";
        for (int i = 0; i < size; i++) cout << i << " ";
        cout << endl;
        for (int i = 0; i < size; i++) {
            cout << i << "    ";
            for (int j = 0; j < size; j++) cout << matrix[i][j] << " ";
            cout << "  " << names[i] << endl;
        }
        cout << "Location index reference:\n";
        for (int i = 0; i < size; i++) cout << i << " = " << names[i] << endl;
    }
    void bfs(string startName) {
        int start = findLocation(startName);
        if (start == -1) {
            cout << "Location not found.\n";
            return;
        }
        bool visited[MAX] = {};
        IntQueue q;
        q.push(start);
        visited[start] = true;
        cout << "BFS: ";
        while (!q.empty()) {
            int v = q.pop();
            cout << names[v] << " ";
            Edge* p = adj[v];
            while (p != NULL) {
                if (!visited[p->to]) {
                    visited[p->to] = true;
                    q.push(p->to);
                }
                p = p->next;
            }
        }
        cout << endl;
    }
    void dfs(string startName) {
        int start = findLocation(startName);
        if (start == -1) {
            cout << "Location not found.\n";
            return;
        }
        bool visited[MAX] = {};
        IntStack st;
        st.push(start);
        visited[start] = true;
        cout << "DFS: ";
        while (!st.empty()) {
            int v = st.pop();
            cout << names[v] << " ";
            Edge* p = adj[v];
            while (p != NULL) {
                if (!visited[p->to]) {
                    visited[p->to] = true;
                    st.push(p->to);
                }
                p = p->next;
            }
        }
        cout << endl;
    }
    void reachable(string a, string b) {
        int start = findLocation(a), end = findLocation(b);
        if (start == -1 || end == -1) {
            cout << "Location not found.\n";
            return;
        }
        bool visited[MAX] = {};
        IntQueue q;
        q.push(start);
        visited[start] = true;
        while (!q.empty()) {
            int v = q.pop();
            Edge* p = adj[v];
            while (p != NULL) {
                if (!visited[p->to]) {
                    visited[p->to] = true;
                    q.push(p->to);
                }
                p = p->next;
            }
        }
        cout << (visited[end] ? "Destination is reachable.\n" : "Destination is not reachable.\n");
    }
    void shortestPath(string a, string b) {
        int start = findLocation(a), end = findLocation(b);
        if (start == -1 || end == -1) {
            cout << "Location not found.\n";
            return;
        }
        const int INF = 1000000000;
        int dist[MAX], parent[MAX];
        bool used[MAX] = {};
        for (int i = 0; i < size; i++) {
            dist[i] = INF;
            parent[i] = -1;
        }
        dist[start] = 0;
        for (int k = 0; k < size; k++) {
            int v = -1;
            for (int i = 0; i < size; i++)
                if (!used[i] && (v == -1 || dist[i] < dist[v])) v = i;
            if (v == -1 || dist[v] == INF) break;
            used[v] = true;
            for (int j = 0; j < size; j++) {
                if (matrix[v][j] > 0 && dist[v] + matrix[v][j] < dist[j]) {
                    dist[j] = dist[v] + matrix[v][j];
                    parent[j] = v;
                }
            }
        }
        if (dist[end] == INF) {
            cout << "No route exists.\n";
            return;
        }
        int path[MAX], count = 0, current = end;
        while (current != -1) {
            path[count++] = current;
            current = parent[current];
        }
        cout << "Recommended Route: ";
        for (int i = count - 1; i >= 0; i--) {
            cout << names[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\nTotal Distance: " << dist[end] << " km\n";
    }
    void minimumNetwork() {
        const int INF = 1000000000;
        if (size == 0) { cout << "No locations in the network.\n"; return; }
        int key[MAX], parent[MAX];
        bool inTree[MAX] = {};
        for (int i = 0; i < size; i++) { key[i] = INF; parent[i] = -1; }
        key[0] = 0;
        int total = 0, added = 0;
        for (int k = 0; k < size; k++) {
            int u = -1;
            for (int i = 0; i < size; i++)
                if (!inTree[i] && (u == -1 || key[i] < key[u])) u = i;
            if (u == -1 || key[u] == INF) break;
            inTree[u] = true;
            added++;
            if (parent[u] != -1) total += key[u];
            for (int v = 0; v < size; v++)
                if (matrix[u][v] > 0 && !inTree[v] && matrix[u][v] < key[v]) {
                    key[v] = matrix[u][v];
                    parent[v] = u;
                }
        }
        if (added != size) {
            cout << "A minimum spanning tree does not exist because the graph is disconnected.\n";
            cout << "Connected component size: " << added << " of " << size << " locations.\n";
            return;
        }
        cout << "Minimum Spanning Tree connections (Prim's algorithm):\n";
        for (int i = 0; i < size; i++)
            if (parent[i] != -1)
                cout << names[parent[i]] << " - " << names[i] << " : " << key[i] << " km\n";
        cout << "Total network cost: " << total << " km\n";
    }
};
