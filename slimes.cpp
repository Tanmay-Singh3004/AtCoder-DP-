#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
const int MOD = 1e9 + 7;
const ll MOD_ = 998244353;
const int INF = 1e9;
const long long LINF = 1e18;
#define SONIC_BOOM()                 \
        ios::sync_with_stdio(false); \
        cin.tie(nullptr);            \
        cout.tie(nullptr);
#define all(v) (v).begin(), (v).end()
#define rall(v) (v).rbegin(), (v).rend()
#define pb push_back
#define eb emplace_back
#define sz(x) (int)(x).size()
#define f first
#define s second
#define VI vector<int>
#define VLL vector<long long>
#define VD vector<double>
#define VPLL vector<pair<ll, ll>>
#define VVI vector<vector<int>>
#define VVLL vector<vector<long long>>
#define VVD vector<vector<double>>
#define VVPLL vector<vector<pair<ll, ll>>>
#define VB vector<bool>
#define VS vector<string>
#define lb(v, target) (lower_bound(all(v), target) - v.begin())
#define ub(v, target) (upper_bound(all(v), target) - v.begin())
#define umap unordered_map
#define heap priority_queue
#ifdef LOCAL
#define debug(x) cerr << #x << " = " << (x) << endl
#else
#define debug(x)
#endif
#define FOR(i, a, b, c) for (ll i = (a); i < (b); i += c)
#define FORD(i, a, b, c) for (ll i = (a); i >= (b); i -= c)
#define EACH(x, v) for (auto &x : (v))
inline void yes() { cout << "YES\n"; }
inline void no() { cout << "NO\n"; }
ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }
ll lcm(ll a, ll b) { return (a / gcd(a, b)) * b; }
ll mod_add(ll a, ll b, ll mod = MOD_) { return (a % mod + b % mod) % mod; }
ll mod_sub(ll a, ll b, ll mod = MOD_) { return (a % mod - b % mod + mod) % mod; }
ll mod_mul(ll a, ll b, ll mod = MOD_) { return ((a % mod) * (b % mod)) % mod; }
ll mod_pow(ll a, ll b, ll mod = MOD_)
{
        ll res = 1;
        while (b)
        {
                if (b & 1)
                        res = (res * a) % mod;
                a = (a * a) % mod;
                b >>= 1;
        }
        return res;
}
struct custom_hash
{
        static uint64_t splitmix64(uint64_t x)
        {
                x += 0x9e3779b97f4a7c15;
                x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
                x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
                return x ^ (x >> 31);
        }
        size_t operator()(uint64_t x) const
        {
                static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
                return splitmix64(x + FIXED_RANDOM);
        }
};
struct DSU
{
        VLL parent, size;

        DSU(ll n)
        {
                parent.resize(n + 1);
                size.resize(n + 1, 1);
                for (ll i = 1; i <= n; i++)
                        parent[i] = i;
        }

        ll find(ll node)
        {
                if (node == parent[node])
                        return node;
                return parent[node] = find(parent[node]);
        }

        bool merge(ll u, ll v)
        {
                ll parent_u = find(u), parent_v = find(v);
                if (parent_u == parent_v)
                        return false;
                if (size[parent_u] < size[parent_v])
                        swap(parent_u, parent_v);
                parent[parent_v] = parent_u;
                size[parent_u] += size[parent_v];
                return true;
        }
};

void solve()
{
        ll n;
        cin >> n;
        VLL a(n);
        VLL prefix(n + 1, 0);
        FOR(i, 0, n, 1)
        {
                cin >> a[i];
                prefix[i + 1] = prefix[i] + a[i];
        }
        /*
        score(l, r) = max for all i , l <= i <= r - 1 score(l , i) + score(i + 1, r)
        */
        auto sum = [&](ll l, ll r)
        {
                return prefix[r] - prefix[l - 1];
        };
        VVLL dp(n + 1, VLL(n + 1, LINF));
        FOR(i, 1, n + 1, 1) dp[i][i] = 0; 
        FORD(i, n, 1, 1)
        {
                FOR(j, i, n + 1, 1)
                {
                        if(i == j)
                        {
                                continue;
                        }

                        FOR(k, i, j, 1)
                        {
                                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] + sum(i,k) + sum(k + 1, j));
                        }
                }
        }
        cout << dp[1][n] << endl;
}

int main()
{
        SONIC_BOOM();
#ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
#endif
        ll t = 1;
        // cin >> t;
        while (t--)
                solve();
        return 0;
}

/**
⠀⠀⠀⠀⠀⠀⠀⠀      ____                                _______
           ,/_    ``-._                          /       \
          ,|:          `'-..__               ___|         |_
         ,|:_                 ``'''-----''''`_::~-.......-'~\
        ,|:_                                 _:    . ' .    :
        |:_                                  _:  .   '   .  |
        |:_                                  _:  '   .   '  |
        |:_                                  _:    ' . '    :
        |:_                    __,,...---...,,:_,.-'''''-.,_/
        |:_              _,.-``                 |     V    |
        |:_           ,-`                       |     I    |
        |:_         ,`                          |     K    |
        `|:_      ,'                            |     I    |
         |:_     /                              |     N    |
         `|:_   /                               |     G    |
          `|:_ :                                |          |
            \: |                                |          |
             \:|                                |          |
              ~⠀⠀⠀⠀⠀⠀⠀⠀
**/