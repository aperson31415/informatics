#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18; // Use a large value for unreachable states

int main() {
  int N, K;
  cin >> N >> K;

  vector<long long> E(K);
  for (int i = 0; i < K; ++i) {
    cin >> E[i];
  }

  sort(E.rbegin(), E.rend());

  vector<vector<long long>> pyramid(N + 1);
  for (int i = 1; i <= N; ++i) {
    pyramid[i].resize(i + 1);
    for (int j = 1; j <= i; ++j) {
      cin >> pyramid[i][j];
    }
  }
  vector<vector<long long>> dp(N + 2, vector<long long>(K + 1, -INF));

  // Base case
  dp[1][0] = pyramid[1][1];
  if (K >= 1) {
    dp[1][1] =
        E[0]; // If we replace the top element with the largest extra number
  }

  // Process row by row
  for (int r = 2; r <= N; ++r) {
    vector<vector<long long>> next_dp(r + 2, vector<long long>(K + 1, -INF));

    for (int c = 1; c <= r; ++c) {
      int max_used = min(r, K);
      for (int used = 0; used <= max_used; ++used) {

        // Keep the original pyramid number
        long long best_prev_keep = -INF;
        // Can come from top-left (c - 1) if c > 1
        if (c > 1 && used <= min(r - 1, K)) {
          best_prev_keep = max(best_prev_keep, dp[c - 1][used]);
        }
        // Can come from top-right (c) if c <= r - 1
        if (c <= r - 1 && used <= min(r - 1, K)) {
          best_prev_keep = max(best_prev_keep, dp[c][used]);
        }

        if (best_prev_keep != -INF) {
          next_dp[c][used] =
              max(next_dp[c][used], best_prev_keep + pyramid[r][c]);
        }

        // Replace the current number with an extra number
        if (used >= 1) {
          long long best_prev_replace = -INF;
          if (c > 1 && (used - 1) <= min(r - 1, K)) {
            best_prev_replace = max(best_prev_replace, dp[c - 1][used - 1]);
          }
          if (c <= r - 1 && (used - 1) <= min(r - 1, K)) {
            best_prev_replace = max(best_prev_replace, dp[c][used - 1]);
          }

          if (best_prev_replace != -INF) {
            long long extra_val = E[used - 1];
            next_dp[c][used] =
                max(next_dp[c][used], best_prev_replace + extra_val);
          }
        }
      }
    }
    // Move to the next row
    dp = move(next_dp);
  }

  long long max_score = -INF;
  for (int c = 1; c <= N; ++c) {
    for (int used = 0; used <= K; ++used) {
      max_score = max(max_score, dp[c][used]);
    }
  }

  cout << max_score;
}
