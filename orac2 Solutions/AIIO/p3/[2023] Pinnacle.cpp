#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// For each query (L, R, id) where a[L] is a maximum of a[L..R],
// compute D(L,R) = sum_{i=L..R} (max(a[i..R]) - a[i]).
vector<ll> solveSide(const vector<ll> &a, int n,
                     const vector<array<int, 2>> &qL, // {L, R} per query id
                     int Q) {
  vector<ll> pre(n + 1, 0);
  for (int i = 1; i <= n; i++)
    pre[i] = pre[i - 1] + a[i];

  vector<vector<pair<int, int>>> byR(n + 1); // R -> list of (L, id)
  for (int i = 0; i < Q; i++)
    byR[qL[i][1]].push_back({qL[i][0], i});

  vector<ll> res(Q, 0);
  vector<int> st(n + 2, 0); // st[1..top] = indices on the monotonic stack
  vector<ll> cum(n + 2,
                 0); // cum[k] = sum over stack entries 1..k of a_j*(j - pg(j))
  int top = 0;

  for (int j = 1; j <= n; j++) {
    // pg(j) = previous index with a >= a[j]
    while (top > 0 && a[st[top]] < a[j])
      top--;
    int pg = (top > 0) ? st[top] : 0;
    top++;
    st[top] = j;
    cum[top] = cum[top - 1] + a[j] * (ll)(j - pg);

    for (auto &[L, id] : byR[j]) {
      // smallest k with st[k] >= L (block containing L)
      int k = int(lower_bound(st.begin() + 1, st.begin() + top + 1, L) -
                  st.begin());
      ll H = (cum[top] - cum[k]) + a[st[k]] * (ll)(st[k] - L + 1);
      res[id] = H - (pre[j] - pre[L - 1]);
    }
  }
  return res;
}

int main() {
  int n, Q;
  scanf("%d %d", &n, &Q);
  vector<ll> a(n + 1);
  for (int i = 1; i <= n; i++)
    scanf("%lld", &a[i]);

  // Sparse table for index of a maximum
  int LOG = 1;
  while ((1 << LOG) <= n)
    LOG++;
  vector<vector<int>> sp(LOG, vector<int>(n + 1));
  for (int i = 1; i <= n; i++)
    sp[0][i] = i;
  for (int k = 1; k < LOG; k++)
    for (int i = 1; i + (1 << k) - 1 <= n; i++) {
      int x = sp[k - 1][i], y = sp[k - 1][i + (1 << (k - 1))];
      sp[k][i] = (a[x] >= a[y]) ? x : y;
    }
  vector<int> lg(n + 2, 0);
  for (int i = 2; i <= n + 1; i++)
    lg[i] = lg[i / 2] + 1;
  auto argmax = [&](int l, int r) {
    int k = lg[r - l + 1];
    int x = sp[k][l], y = sp[k][r - (1 << k) + 1];
    return (a[x] >= a[y]) ? x : y;
  };

  vector<array<int, 2>> right(Q), left(Q);
  for (int i = 0; i < Q; i++) {
    int l, r;
    scanf("%d %d", &l, &r);
    int p = argmax(l, r);
    right[i] = {p, r}; // decreasing side on original array
    left[i] = {n + 1 - p,
               n + 1 - l}; // increasing side = decreasing on reversed array
  }

  vector<ll> b(n + 1);
  for (int i = 1; i <= n; i++)
    b[i] = a[n + 1 - i];

  vector<ll> r1 = solveSide(a, n, right, Q);
  vector<ll> r2 = solveSide(b, n, left, Q);

  for (int i = 0; i < Q; i++)
    printf("%lld\n", r1[i] + r2[i]);
}
