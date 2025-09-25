#include <iostream>
#include <queue>

using namespace std;

void in(int a[1000][1000], int n, int b[], int count)
{
    for (int i = 1; i <= n; i++)
    {
        cout << b[i] << " ";
    }
    cout << endl;
    cout << count;
}

void BFS(int x, int b[], int a[1000][1000], int n)
{
    int Q[1000], cq = 0, dq = 1;
    Q[++cq] = x;
    b[x] = 1;
    while (dq <= cq)
    {
        int u = Q[dq++];
        for (int i = 1; i <= n; i++)
        {
            if (a[u][i] && !b[i])
            {
                Q[++cq] = i;
                b[i] = b[u] + 1;
            }
        }
    }
}

int main()
{
    int a[1000][1000] = {0};
    int b[1000] = {0};
    int n, m, count = 0;
    freopen("bfs.inp", "r", stdin);
    cin >> n; // so ptu
    cin >> m; // so duong lien ket
    for (int i = 1; i <= m; i++)
    {
        int x, y;
        cin >> x >> y;
        a[x][y] == 1;
        a[y][x] == 1;
    }
    for (int i = 1; i <= n; i++)
    {
        if (!b[i])
        {
            BFS(i, b, a, n);
            count++;
        }
    }
    in(a, n, b, count);
    fclose(stdin);
}