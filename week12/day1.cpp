// 1719
#include <bits/stdc++.h>
using namespace std;
const int N = 125;
int a[N][N];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n;i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cin >> a[i][j];
        }
    }

    int ans = -1e9;
    for (int i = 1; i<=n;i++)
    {
        vector<int> col_sum(n+1, 0);
        for (int j = i; j <= n; j++)
        {
            for (int k = 1; k <= n; k++)
            {
                col_sum[k] += a[j][k];
            }
            int cur = 0;
            int max_sub = -1e9;
            for (int k = 1; k <= n; k++)
            {
                cur = max(col_sum[k], cur+col_sum[k]);
                max_sub = max(max_sub, cur);
            }
            ans = max(ans, max_sub);
        }
    }
    cout << ans << endl;
    return 0;
}
// 3397
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m;
    cin >> n >> m;
    vector<vector<int>> d(n+2, vector<int>(n+2, 0));
    for (int i = 0; i < m; i++)
    {
        int x1,x2,y1,y2;
        cin >> x1 >> y1 >> x2 >> y2;
        d[x1][y1] += 1;
        d[x1][y2+1] -= 1;
        d[x2+1][y1] -= 1;
        d[x2+1][y2+1] += 1;
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            d[i][j] += d[i-1][j] + d[i][j-1] - d[i-1][j-1];
        }
    }
    int cnt = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cout << d[i][j] << " ";
        }
        cout << '\n';
    }
    return 0;
}
// 1884
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Rect {
    ll x1, y1, x2, y2;
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Rect> rec(n);
    vector<ll> xs, ys;
    for (int i = 0; i < n; i++)
    {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        rec[i] = {x1, y1, x2, y2};
        xs.push_back(x1);
        xs.push_back(x2);
        ys.push_back(y1);
        ys.push_back(y2);
    }
    // 离散化：排序+去重
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    int szx = xs.size(), szy = ys.size();
    vector<vector<int>> d(szx + 2, vector<int>(szy + 2, 0));

    for (auto &r : rec)
    {
        // 找离散下标
        int lx = lower_bound(xs.begin(), xs.end(), r.x1) - xs.begin();
        int rx = lower_bound(xs.begin(), xs.end(), r.x2) - xs.begin();
        int ly = lower_bound(ys.begin(), ys.end(), r.y2) - ys.begin();
        int ry = lower_bound(ys.begin(), ys.end(), r.y1) - ys.begin();
        // 二维差分
        d[lx][ly]++;
        d[lx][ry]--;
        d[rx][ly]--;
        d[rx][ry]++;
    }

    ll ans = 0;
    for (int i = 0; i < szx - 1; i++)
    {
        for (int j = 0; j < szy - 1; j++)
        {
            // 二维差分前缀和
            if (i > 0) d[i][j] += d[i-1][j];
            if (j > 0) d[i][j] += d[i][j-1];
            if (i > 0 && j > 0) d[i][j] -= d[i-1][j-1];

            if (d[i][j] > 0)
            {
                ll dx = xs[i+1] - xs[i];
                ll dy = ys[j+1] - ys[j];
                ans += dx * dy;
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
