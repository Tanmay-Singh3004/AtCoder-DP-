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
#define V3D vector<vector<vector<ll>>>
#define V3DD vector<vector<vector<double>>>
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


void solve()
{
    ll n;
    cin >> n;

    VLL cnt(4);
    FOR(i,0,n,1){
        ll x;
        cin >> x;
        cnt[x]++;
    }

    V3DD dp(n+1,VVD(n+1,VD(n+1)));
    dp[0][0][0] = 0;
    FOR(thr,0,n+1,1){
        FOR(two,0,n+1,1){
            FOR(one,0,n+1,1){
                ll z = n - thr - two - one;
                ld val = 1;

                if(z == n) continue;

                if(thr + two + one > n) continue;

                if(thr > 0) val += 1.0 * thr/n * dp[thr - 1][two + 1][one];
                if(two > 0) val += 1.0 * two/n * dp[thr][two - 1][one + 1];
                if(one > 0) val += 1.0 * one/n * dp[thr][two][one - 1];

                val /= (1 - 1.0 * z/n);
                dp[thr][two][one] = val;
            }
        }
    }
    cout << dp[cnt[3]][cnt[2]][cnt[1]] << endl;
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