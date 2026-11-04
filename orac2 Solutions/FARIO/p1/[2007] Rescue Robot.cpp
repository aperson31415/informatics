#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int w, h;
  cin >> w >> h;

  vector<string> grid(h);
  int target_r = -1, target_c = -1;

  for (int r = 0; r < h; ++r) {
    cin >> grid[r];
    for (int c = 0; c < w; ++c) {
      if (grid[r][c] == 'U') {
        target_r = r;
        target_c = c;
      }
    }
  }

  int p;
  cin >> p;
  vector<char> steps(p);
  for (int i = 0; i < p; ++i) {
    cin >> steps[i];
  }

  int valid_starts = 0;

  // Try every cell as a potential starting point
  for (int start_r = 0; start_r < h; ++start_r) {
    for (int start_c = 0; start_c < w; ++start_c) {
      if (grid[start_r][start_c] == 'T') {
        continue;
      }

      int curr_r = start_r;
      int curr_c = start_c;

      for (int i = 0; i < p; ++i) {
        int dr = 0, dc = 0;
        char step = steps[i];
        if (step == 'N')
          dr = -1;
        else if (step == 'S')
          dr = 1;
        else if (step == 'E')
          dc = 1;
        else if (step == 'W')
          dc = -1;

        int next_r = curr_r + dr;
        int next_c = curr_c + dc;

        if (next_r >= 0 && next_r < h && next_c >= 0 && next_c < w &&
            grid[next_r][next_c] != 'T') {
          curr_r = next_r;
          curr_c = next_c;
        }
      }

      if (curr_r == target_r && curr_c == target_c) {
        valid_starts++;
      }
    }
  }

  cout << valid_starts;
}
