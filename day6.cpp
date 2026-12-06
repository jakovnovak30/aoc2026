#include <bits/stdc++.h>

using namespace std;

map<int, set<int>> connections;
// map<int, int> dist;

int get_dist(const int k) {
  // if (dist.find(k) != dist.end())
  //   return dist[k];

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

  pair<int, int> best = { 0, 0 };
  for (const auto &[k, v] : connections) {
    int dist = get_dist(k);
    // cout << k << " dist from edge: " << dist << endl;
    if (dist > best.second) best = { k, dist };
  }

  cout << best.first << endl;

  return 0;
}
