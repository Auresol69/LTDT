#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int minDistance(const vector<int> &dist, const vector<bool> &visited)
{
    int min = INT_MAX, minIndex = -1;
    for (int v = 1; v < dist.size(); v++)
        if (!visited[v] && dist[v] < min)
        {
            min = dist[v];
            minIndex = v;
        }
    return minIndex;
}

void dikstra(const vector<vector<int>> &graph, int source)
{
    int n = graph.size();
    vector<int> dist(n, INT_MAX);
    vector<bool> visited(n, false);
    dist[source] = 0;
    for (int count = 0; count < n - 1; count++)
    {
        int u = minDistance(dist, visited);
        visited[u] = true;
        for (int v = 1; v < n; v++)
            if (!visited[v] && graph[u][v] && dist[u] != INT_MAX && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
    }
    for (int i = 1; i < n; ++i)
    {
        if (dist[i] == INT_MAX)
            cout << "Khoảng cách từ " << source << " đến " << i << " là vô cực" << endl;
        else
            cout << "Khoảng cách từ " << source << " đến " << i << " là " << dist[i] << endl;
    }
}

int main()
{
    freopen("Dikstra.inp", "r", stdin);
    freopen("Dikstra.out", "w", stdout);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> graph(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < m; i++)
    {
        int x, y, w;
        cin >> x >> y >> w;
        graph[x][y] = w;
        graph[y][x] = w;
    }
    dikstra(graph, 1);
    return 0;
}
