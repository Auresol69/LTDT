#include <iostream>
#include <vector>
#include <climits>

using namespace std;
void prim(const vector<vector<pair<int, int>>> &a)
{
    int n = a.size(), count = 1, sum = 0;
    vector<pair<int, int>> p(n, {1, INT_MAX});
    p[1].second = 0;
    vector<int> b(n, 0);
    while (count < n)
    {
        int min = INT_MAX, imin = 1;
        for (int i = 1; i < n; i++)
        {
            if (b[i] == 0 && p[i].second < min)
            {
                min = p[i].second;
                imin = i;
            }
        }
        b[imin] = 1;
        sum += min;
        for (int j = 0; j < a[imin].size(); j++)
        {
            pair<int, int> tmp = a[imin][j];
            if (p[tmp.first].second > tmp.second)
            {
                p[tmp.first].second = tmp.second;
                p[tmp.first].first = imin;
            }
        }
        count++;
    }
    cout << sum;
}

int main()
{
    freopen("MST.inp", "r", stdin);
    freopen("MST.out", "w", stdout);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> a(n + 1);
    for (int i = 0; i < m; i++)
    {
        int u, v, s;
        cin >> u >> v >> s;
        a[u].push_back({v, s});
        a[v].push_back({u, s});
    }
    prim(a);
    return 0;
}