#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int minDistance(const vector<pair<int, int>> &dist, const vector<bool> &visited)
{
    int min = INT_MAX, minIndex = -1;
    for (int v = 1; v < dist.size(); v++)
        if (!visited[v] && dist[v].second < min)
        {
            min = dist[v].second;
            minIndex = v;
        }
    return minIndex;
}

void dikstra(const vector<vector<int>> &graph, int source)
{
    int n = graph.size();
    vector<pair<int, int>> dist(n, {source, INT_MAX});
    vector<bool> visited(n, false);
    dist[source].second = 0;
    for (int count = 0; count < n - 1; count++)
    {
        int u = minDistance(dist, visited);
        visited[u] = true;
        for (int v = 1; v < n; v++)
            if (!visited[v] && graph[u][v] && dist[u].second != INT_MAX && dist[u].second + graph[u][v] < dist[v].second)
            {
                dist[v].first = u;
                dist[v].second = dist[u].second + graph[u][v];
            }
    }
    for (int i = 1; i < n; ++i)
    {
        cout << i << " <- " << dist[i].first << " : " << dist[i].second << endl;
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
