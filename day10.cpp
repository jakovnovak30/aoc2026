#include <bits/stdc++.h>

using namespace std;
using ull = unsigned long long;

ull solve_pos(const vector<string> &polje,
    const int start_i, const int start_j)
{
  // (i, j, ctr, dir)
  queue<tuple<int, int, int, int>> q;
  q.push({ start_i, start_j, 0, -1 });
  set<pair<int, int>> visited;
  while (!q.empty()) {
    auto [i, j, steps, last_dir] = q.front();
    q.pop();

    if (polje[i][j] == '@') {
      return steps;
    }
    else if (visited.count({i, j}))
      continue;
    visited.insert({i, j});

    enum Direction {
      LEFT=0, RIGHT, DOWN, UP
    };
    int di[4] = { 0, 0, 1, -1 };
    int dj[4] = {-1, 1, 0,  0 };

    auto check_valid_dir = [&] (Direction dir) {
        int new_i = i + di[dir],
            new_j = j + dj[dir];

        if (new_i < 0 || new_j < 0)
          return false;
        if (new_i >= polje.size() || new_j >= polje[0].size())
          return false;
        if (polje[new_i][new_j] == '#')
          return false;
        return true;
    };

    // if (last_dir == UP) {
    //
    // }
    // else if (last_dir == DOWN) {
    //
    // }
    // else if (last_dir == LEFT) {
    //
    // }
    // else if (last_dir == RIGHT) {
    //
    // }

    for (int dir=0;dir < 4;dir++) {
      int new_i = i + di[dir],
          new_j = j + dj[dir];
      if (check_valid_dir((Direction)dir)) {
        q.push({ new_i, new_j, steps+1, dir });
      }
    }
  }

  return 0;
}

ull solve1(const vector<string> &polje) {
  ull acc = 0;
  for (int i=0;i < polje.size();i++) {
    for (int j=0;j < polje[i].size();j++) {
      if (polje[i][j] == 'S') {
        acc += solve_pos(polje, i, j);
      }
    }
  }

  return acc;
}

int main() {
  freopen("input.txt", "r", stdin);

  vector<string> polje;
  string line;
  ull acc = 1;

  auto print_polje = [&]() {
    for (auto &line : polje)
      cout << line << endl;
  };

  while (getline(cin, line)) {
    if (line == "") {
      acc *= solve1(polje);
      polje.clear();
    }
    else {
      polje.push_back(std::move(line));
    }
  }

  acc *= solve1(polje);
  polje.clear();
  cout << "part1: " << acc << endl;
  return 0;
}
