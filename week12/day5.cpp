// 2032 扫描
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,k;
    cin >> n >>k;
    vector<ll> vec(n);
    for(int i = 0;i<n;i++)
    {
        cin >> vec[i];
    }

    deque<ll> q;
    for(ll i = 0; i<n;i++)
    {
        while(!q.empty() && q.front() <= i-k) q.pop_front();
        while(!q.empty() && vec[q.back()] < vec[i]) q.pop_back();
        q.push_back(i);
        if (i >= k-1)
        {
            cout << vec[q.front()] << endl;
        }
    }

    return 0;
}
