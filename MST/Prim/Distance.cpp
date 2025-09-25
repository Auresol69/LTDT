#include <iostream>
#include <vector>
#include <climits>

using namespace std;

void Prim(const vector<vector<pair<int, int>>> &a)
{
    int n = a.size(), count = 0, sum = 0;
    vector<pair<int, int>> p(n, {1, INT_MAX});
    p[1].second = 0;
    vector<int> visited(n, 0);

    while (count < n)
    {
        int imin = 1, min = INT_MAX;
        for (int i = 1; i < n; i++)
        {
            if (visited[i] == 0 && p[i].second < min)
            {
                min = p[i].second;
                imin = i;
            }
        }

        visited[imin] = 1;
        sum += min;
        count++;

        for (const auto &tmp : a[imin])
        {
            if (visited[tmp.first] == 0 && p[tmp.first].second > tmp.second)
            {
                p[tmp.first].second = tmp.second;
                p[tmp.first].first = imin;
            }
        }
    }

    cout << "Tong chi phi xay dung toi thieu: " << sum << endl;
    for (int i = 1; i < n; i++)
    {
        cout << p[i].first << " " << i << " voi trong so: " << p[i].second << endl;
    }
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
    Prim(a);
    return 0;
}
