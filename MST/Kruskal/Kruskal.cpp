#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct edge
{
    int u, v, weight;
};
int n, m;
const int maxn = 1001;
int parent[maxn], sz[maxn];
vector<edge> canh;
void make_set()
{
    for (int i = 0; i <= n; i++)
    {
        parent[i] = i;
        sz[i] = 1;
    }
}

int find_set(int v)
{
    if (parent[v] == v)
        return v;
    return parent[v] = find_set(parent[v]);
}

bool union_set(int a, int b)
{
    a = find_set(a);
    b = find_set(b);
    if (a == b)
        return false;
    if (sz[a] < sz[b])
        swap(a, b);
    parent[b] = a;
    sz[a] += sz[b];
    return true;
}

void inp()
{
    cin >> n >> m;
    for (int i = 0; i < m; i++)
    {
        int x, y, w;
        cin >> x >> y >> w;
        edge tmp = {x, y, w};
        canh.push_back(tmp);
    }
}

bool cmp(edge a, edge b) { return (a.weight < b.weight); }

void swap(edge &a, edge &b)
{
    edge t = a;
    a = b;
    b = t;
}

void sort(vector<edge> &canh, bool (*cmp)(edge, edge))
{
    for (int i = 0; i < canh.size() - 1; i++)
    {
        for (int j = i + 1; j < canh.size(); j++)
        {
            if (!cmp(canh[i], canh[j]))
                swap(canh[i], canh[j]);
        }
    }
}

void kruskal()
{
    vector<edge> mst;
    int d = 0;
    sort(canh, cmp);
    for (int i = 0; i < canh.size(); i++)
    {
        if (mst.size() == n - 1)
            break;
        edge tmp = canh[i];
        if (union_set(tmp.u, tmp.v))
        {
            mst.push_back(tmp);
            d += tmp.weight;
        }
    }
    if (mst.size() != n - 1)
        cout << "Do thi khong lien thong!\n";
    else
    {
        cout << d << endl;
        for (auto &tmp : mst)
        {
            cout << tmp.u << " " << tmp.v << " " << tmp.weight << endl;
        }
    }
}

main()
{
    freopen("Kruskal.inp", "r", stdin);
    freopen("Kruskal.out", "w", stdout);
    inp();
    make_set();
    kruskal();
}
