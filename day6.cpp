#include <bits/stdc++.h>
#include <utility>

using namespace std;

map<int, set<int>> connections;

int get_dist(const int k) {
  queue<pair<int, int>> q;
  set<int> visited;

  q.push({ k, 0 });
  while (!q.empty()) {
    auto [curr, d] = q.front();
    q.pop();

    if (visited.count(curr)) continue;
    visited.insert(curr);

    if (connections[curr].size() == 2) {
      // dist[k] = d;
      return d;
    }
    for (auto x : connections[curr]) {
      q.push({ x, d + 1 });
    }
  }

  return 0;
}

int get_dist(const int k, const int target) {
  queue<pair<int, int>> q;
  set<int> visited;

  q.push({ k, 0 });
  while (!q.empty()) {
    auto [curr, d] = q.front();
    q.pop();

    if (visited.count(curr)) continue;
    visited.insert(curr);

    if (curr == target) {
      return d;
    }
    for (auto x : connections[curr]) {
      q.push({ x, d + 1 });
    }
  }

  return 0;
}

int main() {
  freopen("input.txt", "r", stdin);

  string line;
  while (cin >> line) {
    int key = stoi(line.substr(0, line.find_first_of('-')));
    line = line.substr(line.find_first_of('-')+1);

    string curr = "";
    for (const auto &c : line) {
      if (c != ',') {
        curr += c;
        continue;
      }

      int num = stoi(curr);
      connections[key].insert(num);
      connections[num].insert(key);
      curr = "";
    }

    int num = stoi(curr);
    connections[key].insert(num);
    connections[num].insert(key);
  }

  // part1
  // pair<int, int> best = { 0, 0 };
  // for (const auto &[k, v] : connections) {
  //   int dist = get_dist(k);
  //   // cout << k << " dist from edge: " << dist << endl;
  //   if (dist > best.second) best = { k, dist };
  // }
  // cout << "part1: " << best.first << endl;

  // part2
  vector<int> xs = {47, 29, 56};
  vector<int> ys = {30, 59, 35};

  int new_point_index;
  for (const auto &[k, v] : connections) {
    vector<pair<int, int>> candidates;

    if (k <= 3) continue;

    int dist1 = get_dist(k, 1);
    int dist2 = get_dist(k, 2);
    int dist3 = get_dist(k, 3);

    for (int x=0;x <= 100;x++) {
      for (int y=0;y <= 100;y++) {
        if (abs(x - xs[0]) + abs(y - ys[0]) != dist1) continue;
        if (abs(x - xs[1]) + abs(y - ys[1]) != dist2) continue;
        if (abs(x - xs[2]) + abs(y - ys[2]) != dist3) continue;

        candidates.push_back({ x, y });
      }
    }

    if (candidates.size() == 1 && k == 68) {
      xs.push_back(candidates[0].first);
      ys.push_back(candidates[0].second);
      new_point_index = k;
      cout << "found index: " << k << endl;
      goto found;
    }
  }
found:
  int dist1 = get_dist(2026, 1);
  int dist2 = get_dist(2026, 2);
  int dist3 = get_dist(2026, 3);
  int dist4 = get_dist(2026, 68);

  for (int x=0;x <= 100;x++) {
    for (int y=0;y <= 100;y++) {
      if (abs(x - xs[0]) + abs(y - ys[0]) != dist1) continue;
      if (abs(x - xs[1]) + abs(y - ys[1]) != dist2) continue;
      if (abs(x - xs[2]) + abs(y - ys[2]) != dist3) continue;
      if (abs(x - xs[3]) + abs(y - ys[3]) != dist4) continue;

      cout << "valid (x,y) is: " << x << ' ' << y << endl;
    }
  }

  // int dist1 = get_dist(7, 1);
  // int dist2 = get_dist(7, 2);
  // int dist3 = get_dist(7, 3);
  //
  // cout << "dist from 7 to 1: " << dist1 << endl;
  // cout << "dist from 7 to 2: " << dist2 << endl;
  // cout << "dist from 7 to 3: " << dist3 << endl;
  //
  // for (int x=0;x <= 100;x++) {
  //   for (int y=0;y <= 100;y++) {
  //     // 1 -> (11, 22)
  //     // 2 -> (10, 22)
  //     // 3 -> (12, 20)
  //     if (abs(x - 11) + abs(y - 20) != dist1) continue;
  //     if (abs(x - 10) + abs(y - 22) != dist2) continue;
  //     if (abs(x - 12) + abs(y - 20) != dist3) continue;
  //
  //     cout << "valid (x,y) is: " << x << ' ' << y << endl;
  //   }
  // }

  return 0;
}
