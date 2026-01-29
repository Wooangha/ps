#include <bits/stdc++.h>
#define endl '\n'

using namespace std;
using ll = long long;
using pii = pair<int, int>;

int n, m;
string g[1010];
ll ans = LLONG_MAX;

vector<pii> stores;
pii start_pos;

int dist[1010][1010];
int store_dist[25][25];
bool store_visited[25];

int dr[] = {0, 0, -1, 1};
int dc[] = {-1, 1, 0, 0};

void setup() {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (g[i][j] == 'K') {
        stores.push_back({i, j});
      } else if (g[i][j] == 'S') {
        start_pos = {i, j};
        stores.push_back({i, j});
      }
    }
  }
}

void bfs(int idx) {
  for (int i = 0; i < n; i++) {
    memset(dist[i], -1, sizeof(int) * m);
  }

  queue<pii> q;
  pii start_node = stores[idx];

  q.push(start_node);
  dist[start_node.first][start_node.second] = 0;

  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop();

    for (int i = 0; i < 4; i++) {
      int nr = r + dr[i];
      int nc = c + dc[i];

      if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
      if (g[nr][nc] == 'X') continue;
      if (dist[nr][nc] != -1) continue;

      dist[nr][nc] = dist[r][c] + 1;
      q.push({nr, nc});
    }
  }

  for (int i = 0; i < stores.size(); i++) {
    int d = dist[stores[i].first][stores[i].second];
    if (d == -1)
      store_dist[idx][i] = 1e9;
    else
      store_dist[idx][i] = d;
  }
}

void dfs(int idx, int depth, ll cost) {
  if (cost >= ans) return;

  if (depth == 5) {
    ans = min(ans, cost);
    return;
  }

  store_visited[idx] = true;
  for (int i = 0; i < stores.size(); i++) {
    if (!store_visited[i]) {
      if (store_dist[idx][i] == 1e9) continue;
      dfs(i, depth + 1, cost + store_dist[idx][i]);
    }
  }
  store_visited[idx] = false;
}

void solve() {
  setup();
  for (int i = 0; i < stores.size(); i++) {
    bfs(i);
  }

  int start_idx = -1;
  for (int i = 0; i < stores.size(); i++) {
    if (stores[i] == start_pos) {
      start_idx = i;
      break;
    }
  }

  dfs(start_idx, 0, 0);

  if (ans >= LLONG_MAX)
    cout << -1;
  else
    cout << ans;
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  cin >> n >> m;
  for (int i = 0; i < n; i++) cin >> g[i];
  solve();
  return 0;
}