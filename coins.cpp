#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const long long LINF = 1e18;
#define SONIC_BOOM()             \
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
#define VVPII vector<vector<pair<int, int>>>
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
ll mod_add(ll a, ll b, ll mod = MOD) { return (a % mod + b % mod) % mod; }
ll mod_sub(ll a, ll b, ll mod = MOD) { return (a % mod - b % mod + mod) % mod; }
ll mod_mul(ll a, ll b, ll mod = MOD) { return ((a % mod) * (b % mod)) % mod; }
ll mod_pow(ll a, ll b, ll mod = MOD)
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

const ll VALUE = 1e5 + 1;

void solve()
{
    int n;
    cin >> n;
    vector<double> prob(n);
    for (int i = 0; i < n; ++i) {
        cin >> prob[i];
    }

    vector<vector<double>> dp(n + 1, vector<double>(n + 1, 0));
    dp[0][0] = 1.0;

    for (int i = 1; i <= n; ++i) {
        for (int h = 0; h <= i; ++h) {
            dp[i][h] = dp[i - 1][h] * (1 - prob[i - 1]);
            if (h > 0) {
                dp[i][h] += dp[i - 1][h - 1] * prob[i - 1];
            }
        }
    }

    double result = 0.0;
    for (int h = n / 2 + 1; h <= n; ++h) {
        result += dp[n][h];
    }

    cout << fixed << setprecision(10) << result << '\n';
}

int main()
{
    SONIC_BOOM();
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ll t = 1;
    //cin >> t;
    while (t--)
        solve();
    return 0;
}

/**
⠀⠀⠀⠀⠀⠀⠀⠀    ____                                _______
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