#include <iostream>
#include <stack>
#include <climits>
#include <vector>

using namespace std;

void DFS(int x, vector<int> &visited, const vector<vector<pair<int, int>>> &a2, int n, int lienthong)
{
    stack<int> st;
    st.push(x);
    visited[x] = lienthong;
    while (!st.empty())
    {
        int u = st.top();
        st.pop();
        for (int i = 0; i < a2[u].size(); i++)
        {
            int v = a2[u][i].first;
            if (!visited[v])
            {
                st.push(v);
                visited[v] = lienthong;
            }
        }
    }
}

void remove()
{
}

bool isBridge()
{
}

int main()
{
    int n, m, count = 0, max = 0, min = INT_MAX;
    vector<int> visited(n + 1, 0);
    freopen("dothi2.inp", "r", stdin);
    freopen("dothi2.out", "w", stdout);
    cin >> n >> m;
    vector<vector<pair<int, int>>> a2(n + 1);
    for (int i = 0; i < m; i++)
    {
        int v, u, s;
        cin >> v >> u >> s;
        a2[v].push_back({u, s});
        a2[u].push_back({v, s});
    }
    a2[1].pop_back();
    for (int i = 1; i <= n; i++)
    {
        cout << i << ": ";
        for (int j = 0; j < a2[i].size(); j++)
        {
            cout << "{" << a2[i][j].first << " " << a2[i][j].second << "}";
        }
        cout << endl;
    }
    for (int i = 1; i <= n; i++)
    {
        if (!visited[i])
        {
            DFS(i, visited, a2, n, count + 1);
            count++;
        }
    }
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
}