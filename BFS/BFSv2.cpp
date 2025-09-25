#include <iostream>
#include <queue>

using namespace std;

void BFS(const int &x, int b[], const int a[100][100], const int &n)
{
    queue<int> q;
    q.push(x);
    b[x] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = 1; i <= n; i++)
        {
            if (a[u][i] && !b[i])
            {
                q.push(i);
                b[i] = b[u] + 1;
            }
        }
    }
}

int main()
{
    int n, b[100] = {0}, m, count = 0;
    int a[100][100] = {0};
    freopen("bfs.inp", "r", stdin);
    freopen("bfs.out", "w", stdout);
    cin >> n >> m;
    for (int i = 0; i < m; i++)
    {
        int x, y;
        cin >> x >> y;
        a[x][y] = 1;
        a[y][x] = 1;
    }
    for (int i = 1; i <= n; i++)
    {
        if (!b[i])
        {
            BFS(i, b, a, n);
            count++;
        }
    }
    for (int i = 1; i <= n; i++)
    {
        cout << b[i] << " ";
    }
    // for (int i = 1; i <= n; i++)
    // {
    //     for (int j = 1; j <= n; j++)
    //     {
    //         cout << a[i][j] << " ";
    //     }
    //     cout << endl;
    // }
    cout << endl;
    cout << count << endl;
    fclose(stdin);
    fclose(stdout);
    return 0;
}