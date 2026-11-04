#include <bits/stdc++.h>
using namespace std;
 
struct Street {
    int u, v, style;
};
 
const int INF = 1e9;
 
int main() {
    freopen("drivein.txt","r",stdin);
    freopen("driveout.txt","w",stdout);
    int S; cin >> S;
 
    vector<int> songs(S + 1);
    for (int i = 1; i <= S; ++i) cin >> songs[i];
 
    int N, H; cin >> N >> H;
    int T; cin >> T;
    
    vector<Street> streets(T);
    for (int i = 0; i < T; ++i) cin >> streets[i].u >> streets[i].v >> streets[i].style;
 
    vector<int> prev_dp(N + 1, INF), curr_dp(N + 1, INF);
 
    prev_dp[H] = 0;
 
    for (int i = 1; i <= S; ++i) {
        fill(curr_dp.begin(), curr_dp.end(), INF);
 
        int current_song = songs[i];
 
        for (const auto& street : streets) {
            int u = street.u;
            int v = street.v;
            int cost = (street.style == current_song) ? 0 : 1;
 
            if (prev_dp[u] != INF) curr_dp[v] = min(curr_dp[v], prev_dp[u] + cost);
            if (prev_dp[v] != INF) curr_dp[u] = min(curr_dp[u], prev_dp[v] + cost);
        }
 
        prev_dp = curr_dp;
    }
 
    cout << prev_dp[H];
}
