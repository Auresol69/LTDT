#include <iostream>
#include <vector>
#include <climits>
using namespace std;
int main()
{
    int a[100][100]={0};
    int n,m,u,v,w;
    vector<int>le,chan,codon;
    freopen("dothi.inp","r",stdin);
    cin>>n>>m;
    freopen("dothi.out","w",stdout);
    for (int j=1;j<=m;j++)
    {
        cin>>u>>v>>w;
        a[u][v]=w;
        a[v][u]=w;
    }
    for (int i=1;i<=n;i++)
    {
        int dem=0;
        for (int j=1;j<=n;j++)
        { 
            if (a[i][j]>0)
            dem++;
        }
        if(dem%2!=0)
        {
            le.push_back(i);
            continue;
        }
        if(dem%2==0)
        {
            if (dem==0)
            codon.push_back(i);
            chan.push_back(i);
            continue;
        }
    }
    for (int i=0; i<le.size(); i++)
    {
        cout<<le[i]<<" ";
    }
    cout<<endl;
    for (int i=0;i<chan.size();i++)
    {
        cout<<chan[i]<<" ";
    }
    cout<<endl;
    for (int i=0;i<codon.size();i++)
    {
        cout<<codon[i]<<" ";
    }
    cout<<endl;
    int max = 0, imax = 1, imin = 1, min = INT_MAX;
    for (int i = 1; i <= n; i++) {
        int tong = 0;
        for (int j = 1; j <= n; j++) {
            tong += a[i][j];
        }
        if (tong > max) {
            max = tong;
            imax = i;
        }
        if (tong < min) {
            min = tong;
            imin = i;
        }
    }
    cout<<imax<<endl<<imin;
    fclose(stdin);
    fclose(stdout);
    return 0;
}