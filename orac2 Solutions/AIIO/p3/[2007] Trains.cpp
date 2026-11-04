#include <bits/stdc++.h>
using namespace std;

struct State {
  long long cost;
  int u;
  int v_idx;

  bool operator>(const State &other) const { return cost > other.cost; }
};

int main() {
  freopen("trains.in", "r", stdin);
  freopen("trains.out", "w", stdout);
  int n;
  cin >> n;

  int s, f;
  cin >> s >> f;

  vector<int> d(n + 1);
  vector<int> unique_vouchers;
  for (int i = 1; i <= n; ++i) {
    cin >> d[i];
    unique_vouchers.push_back(d[i]);
  }

  sort(unique_vouchers.begin(), unique_vouchers.end());
  unique_vouchers.erase(unique_vouchers.end(), unique_vouchers.end());

  auto get_v_idx = [&](int val) {
    return lower_bound(unique_vouchers.begin(), unique_vouchers.end(), val) -
           unique_vouchers.begin();
  };

  int k;
  cin >> k;

  vector<vector<pair<int, int>>> adj(n + 1);
  for (int i = 0; i < k; ++i) {
    int u, v, c;
    cin >> u >> v >> c;
    adj[u].push_back({v, c});
    adj[v].push_back({u, c});
  }

  int num_v = unique_vouchers.size();
  const long long INF = 1e18;

  vector<vector<long long>> dist(n + 1, vector<long long>(num_v, INF));
  priority_queue<State, vector<State>, greater<State>> pq;

  int start_v_idx = get_v_idx(d[s]);
  dist[s][start_v_idx] = 0;
  pq.push({0, s, start_v_idx});

  while (!pq.empty()) {
    State current = pq.top();
    pq.pop();

    long long cost = current.cost;
    int u = current.u;
    int v_idx = current.v_idx;

    if (u == f) {
      cout << cost << "\n";
      return 0;
    }

    if (cost > dist[u][v_idx])
      continue;

    int current_v = unique_vouchers[v_idx];

    int station_v = d[u];
    if (station_v > current_v) {
      int new_v_idx = get_v_idx(station_v);
      if (cost < dist[u][new_v_idx]) {
        dist[u][new_v_idx] = cost;
        pq.push({cost, u, new_v_idx});
      }
    }

    for (const auto &edge : adj[u]) {
      int neighbor = edge.first;
      int base_c = edge.second;

      long long trip_cost = max(0, base_c - current_v);
      long long new_cost = cost + trip_cost;

      if (new_cost < dist[neighbor][v_idx]) {
        dist[neighbor][v_idx] = new_cost;
        pq.push({new_cost, neighbor, v_idx});
      }
    }
  }
}
