#include <vector>
#include <limits.h>
#include <cstdio>
#include <iostream>
using namespace std;
void Prim(vector<vector<pair<int, int>>> &a)
{
    int n = a.size(), sum = 0, count = 1;
    vector<int> b(n, 0);
    vector<int> p(n, 1), d(n, INT_MAX);
    d[1] = 0;
    while (count < n)
    {
        int min = INT_MAX, imin = 1;
        for (int i = 1; i < n; i++)
        {
            if (b[i] == 0 && d[i] < min)
            {
                min = d[i];
                imin = i;
            }
        }
        b[imin] = 1; // đỉnh imin đã đc chọn
        sum += min;  // tính tổng của cây khung
        for (auto &i : a[imin])
            if (b[i.first] == 0 && i.second < d[i.first])
            {
                d[i.first] = i.second;
                p[i.first] = imin;
            }
        count++;
    }
    for (int i = 2; i < n; i++)
        cout << "(" << i << "," << p[i] << "),";
    cout << "MST=" << sum;
}
int main()
{
    int n, m, u, v, w;
    freopen("Distancee.inp", "r", stdin);
    freopen("Distancee.out", "w", stdout);
    cin >> n >> m;
    vector<vector<pair<int, int>>> a(n + 1);
    for (int i = 0; i < m; i++)
    {
        cin >> u >> v >> w;
        a[u].push_back({v, w});
        a[v].push_back({u, w});
    }
    Prim(a);
    return 0;
}