#include <iostream>
#include <stack>
#include <climits>

using namespace std;

void DFS(int x, int visited[], int a[100][100], int n, int lienthong)
{
    stack<int> st;
    st.push(x);
    visited[x] = lienthong;
    while (!st.empty())
    {
        int u;
        for (int i = 1; i <= n; i++)
        {
            u = st.top();
            if (a[i][u] && !visited[i])
            {
                st.push(i);
                visited[i] = lienthong;
            }
        }
        st.pop();
    }
}

int main()
{
    int n, visited[100] = {0}, m, count = 0, max = 0, min = INT_MAX;
    int a[100][100] = {0};
    freopen("dothi2.inp", "r", stdin);
    freopen("dothi2.out", "w", stdout);
    cin >> n >> m;
    for (int i = 0; i < n; i++)
    {
        int v, u, s;
        cin >> v >> u >> s;
        a[v][u] = s;
        a[u][v] = s;
    }
    for (int i = 1; i <= n; i++)
    {
        if (!visited[i])
        {
            DFS(i, visited, a, n, count + 1);
            count++;
        }
    }
    // for (int i = 1; i <= n; i++)
    // {
    //     for (int j = 1; j <= n; j++)
    //     {
    //         cout << a[i][j] << " ";
    //     }
    //     cout << endl;
    // }
    // cout << endl;
    // cout << count << endl;
    cout << "So thanh phan lien thong = " << count << endl;
    for (int i = 1; i <= count; i++)
    {
        cout << "Cac dinh cua thanh phan lien thong " << i << " la = ";
        for (int j = 1; j <= n; j++)
        {
            if (visited[j] == i)
            {
                cout << j << " ";
            }
        }
        cout << endl;
    }
    for (int i = 1; i <= count; i++)
    {
        int tong = 0;
        for (int j = 1; j <= n; j++)
        {
            for (int z = 1; z <= n; z++)
            {
                if (visited[j] == i)
                {
                    tong += a[j][z];
                }
            }
        }
        if (tong > max)
            max = tong;
        if (tong < min)
            min = tong;
    }
    cout << "Thanh phan lien thong co tong trong so lon I = " << max / 2 << endl;
    cout << "Thanh phan lien thong co tong trong so nho I = " << min / 2;
    fclose(stdin);
    fclose(stdout);
    return 0;
}