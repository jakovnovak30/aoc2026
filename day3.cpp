#include <bits/stdc++.h>
#include <cassert>
#include <cstdio>

using namespace std;

int main() {
  freopen("input.txt", "r", stdin);

  string line;
  set<pair<int, int>> trees;
  size_t N=0, M=0;
  while (cin >> line) {
    if (!M)
      M = line.size();
    else
      assert(M == line.size());

    int lx=0;
    for (const auto &c : line) {
      if (c == '#') {
        trees.insert({ lx, N });
      }

      lx++;
    }
    N++;
  }

  size_t ctr = 0;
  for (auto it1 = trees.begin();it1 != trees.end();it1++) {
    auto it2 = it1;
    for (it2++;it2 != trees.end();it2++) {
      auto [x1, y1] = *it1;
      auto [x2, y2] = *it2;

      if (y1 != y2)
        continue;

      assert(x1 != x2);

      int delta = abs(x1 - x2);
      int basex = min(x1, x2);
      if (trees.count({ basex, y1 + delta }) &&
          trees.count({ basex + delta, y1 + delta})) {
        ctr++;
      }
    }
  }

  cout << ctr << endl;

  // part2
  ctr = 0;
  for (auto it1 = trees.begin();it1 != trees.end();it1++) {
    auto it2 = it1;
    for (it2++;it2 != trees.end();it2++) {
      auto [x1, y1] = *it1;
      auto [x2, y2] = *it2;

      int dx = x2 - x1;
      int dy = y2 - y1;

      if (trees.count({ x1 - dy, y1 + dx }) &&
          trees.count({ x2 - dy, y2 + dx})) {
        ctr++;
      }
    }
  }
  ctr >>= 1;
  cout << ctr << endl;

  return 0;
}
