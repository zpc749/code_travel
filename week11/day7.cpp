// 洛谷1496
// 法一
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Seg {
    ll l, r;
    bool operator<(const Seg& o) const {
        return l < o.l;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Seg> s(n);
    for(int i=0;i<n;i++){
        cin >> s[i].l >> s[i].r;
    }
    sort(s.begin(), s.end());

    ll ans = 0;
    ll L = s[0].l, R = s[0].r;
    for(int i=1;i<n;i++)
    {
        if(s[i].l > R)
        {
            ans += R - L;
            L = s[i].l;
            R = s[i].r;
        }
        else
        {
            R = max(R, s[i].r);
        }
    }
    ans += R - L; // 最后一段
    cout << ans << '\n';
    return 0;
}

// 法2
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<ll> all;
    vector<pair<ll,ll>> seg(n);
    for(int i=0;i<n;i++)
    {
        ll a,b;
        cin >> a >> b;
        seg[i] = {a,b};
        all.push_back(a);
        all.push_back(b);
    }
    // 离散化：排序+去重
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    int sz = all.size();
    vector<int> d(sz, 0);

    for(auto &p : seg)
    {
        int l = lower_bound(all.begin(), all.end(), p.first) - all.begin();
        int r = lower_bound(all.begin(), all.end(), p.second) - all.begin();
        d[l]++;
        d[r]--;
    }
    ll ans = 0;
    int cnt = 0;
    for(int i=0;i<sz-1;i++)
    {
        cnt += d[i];
        if(cnt > 0)
        {
            ans += all[i+1] - all[i];
        }
    }
    cout << ans << '\n';
    return 0;
}



// 8218
#include <bits/stdc++.h>
using namespace std;

void query(int l, int r, int pre[])
{
    cout << pre[r] - pre[l-1] << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    int a[n];
    for (int i = 0; i < n; i++) cin >> a[i];

    int pre[n+1];
    pre[0] = 0;
    for(int i = 1; i <= n;i++)
    {
        pre[i] = pre[i-1] + a[i-1];
    }

    int m;
    cin >> m;
    while(m--)
    {
        int l,r;
        cin >> l >> r;
        query(l,r,pre);
    }
    return 0;
}
// 2367
#include <bits/stdc++.h>
#define ll long long
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n,p;
    cin >> n >> p;

    vector<ll> di(n+2, 0);
    for(ll i = 1; i <= n; i++)
    {
        ll val;
        cin >> val;
        di[i] += val;
        di[i+1] -= val;
    }

    while(p--)
    {
        ll x,y,z;
        cin >> x >> y >>z;

        di[x] += z;
        di[y+1] -= z;
    }
    ll ans = 1e18;
    ll cur = 0;
    for (ll i = 1; i <= n; i++)
    {
        cur += di[i];
        if (cur < ans)
        {
            ans = cur;
        }
    }
    cout << ans <<endl;
    return 0;
}
