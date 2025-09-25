#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
#include <algorithm>
using namespace std;

// Biểu diễn đồ thị bằng danh sách kề
struct Edge
{
    int vertex;
    int weight;
};

void readGraph(string filename, vector<vector<Edge>> &adjList, int &n, int &m)
{
    ifstream infile(filename);
    if (!infile.is_open())
    {
        cerr << "Không thể mở file!" << endl;
        exit(1);
    }

    infile >> n >> m;
    adjList.resize(n + 1); // Số đỉnh từ 1 đến n

    for (int i = 0; i < m; i++)
    {
        int v, u, s;
        infile >> v >> u >> s;
        adjList[v].push_back({u, s});
    }

    infile.close();
}

// Tìm kiếm sâu (DFS)
void DFS(int start, vector<vector<Edge>> &adjList, vector<bool> &visited)
{
    visited[start] = true;
    for (const auto &edge : adjList[start])
    {
        if (!visited[edge.vertex])
        {
            DFS(edge.vertex, adjList, visited);
        }
    }
}

// Tìm kiếm rộng (BFS)
void BFS(int start, vector<vector<Edge>> &adjList, vector<bool> &visited)
{
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        for (const auto &edge : adjList[current])
        {
            if (!visited[edge.vertex])
            {
                visited[edge.vertex] = true;
                q.push(edge.vertex);
            }
        }
    }
}

// Tìm đỉnh nối với nhiều/ít đỉnh nhất
void findDegrees(vector<vector<Edge>> &adjList, int &maxVertex, int &minVertex)
{
    int maxDegree = 0, minDegree = INT_MAX;
    maxVertex = -1, minVertex = -1;

    for (int i = 1; i < adjList.size(); i++)
    {
        int degree = adjList[i].size();
        if (degree > maxDegree)
        {
            maxDegree = degree;
            maxVertex = i;
        }
        if (degree < minDegree)
        {
            minDegree = degree;
            minVertex = i;
        }
    }
}

int main()
{
    vector<vector<Edge>> adjList;
    int n, m;

    // Đọc đồ thị từ file
    readGraph("dothi3.inp", adjList, n, m);

    // Tìm đỉnh nối với nhiều đỉnh nhất và ít đỉnh nhất
    int maxVertex, minVertex;
    findDegrees(adjList, maxVertex, minVertex);

    cout << "Đỉnh nối với nhiều đỉnh nhất: " << maxVertex << " (số cạnh: " << adjList[maxVertex].size() << ")" << endl;
    cout << "Đỉnh nối với ít đỉnh nhất: " << minVertex << " (số cạnh: " << adjList[minVertex].size() << ")" << endl;

    // Kiểm tra duyệt đồ thị bằng DFS và BFS
    vector<bool> visited(n + 1, false);
    cout << "Duyệt đồ thị bằng DFS bắt đầu từ đỉnh 1:" << endl;
    DFS(1, adjList, visited);

    fill(visited.begin(), visited.end(), false);
    cout << "\nDuyệt đồ thị bằng BFS bắt đầu từ đỉnh 1:" << endl;
    BFS(1, adjList, visited);

    return 0;
}
