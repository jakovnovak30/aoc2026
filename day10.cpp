#include <bits/stdc++.h>
#include <pthread.h>
#include <stdexcept>

using namespace std;
using ull = unsigned long long;

ull solve_pos(const vector<string> &polje,
    const int start_i, const int start_j)
{
  // (i, j, ctr, dir)
  queue<tuple<int, int, int>> q;
  q.push({ start_i, start_j, 0 });
  set<pair<int, int>> visited;
  while (!q.empty()) {
    auto [i, j, steps] = q.front();
    q.pop();

    if (polje[i][j] == 'S') {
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

    for (int dir=0;dir < 4;dir++) {
      int new_i = i + di[dir],
          new_j = j + dj[dir];
      if (check_valid_dir((Direction)dir)) {
        q.push({ new_i, new_j, steps+1 });
      }
    }
  }

  return 0;
}

namespace directions {
  enum Direction {
    LEFT=0, RIGHT, DOWN, UP
  };
  int di[4] = { 0, 0, 1, -1 };
  int dj[4] = {-1, 1, 0,  0 };
  auto to_string = [](Direction dir) {
    switch(dir) {
      case LEFT:
        return "L";
      case RIGHT:
        return "R";
      case UP:
        return "U";
      case DOWN:
        return "D";
      default:
        return "?";
    }
  };

  auto to_dir = [] (char c) {
    switch(c) {
      case 'L':
        return LEFT;
      case 'R':
        return RIGHT;
      case 'U':
        return UP;
      case 'D':
        return DOWN;
      default:
        throw runtime_error("unknown move");
    }
  };
};

ull solve1(const vector<string> &polje) {
  ull acc = 0;
  for (int i=0;i < polje.size();i++) {
    for (int j=0;j < polje[i].size();j++) {
      if (polje[i][j] == '@') {
        acc += solve_pos(polje, i, j);
      }
    }
  }

  return acc;
}

ull solve2(const vector<string> &polje) {
  vector<pair<int, int>> starting_positions,
                         target_positions;
  for (int i=0;i < polje.size();i++) {
    for (int j=0;j < polje[i].size();j++) {
      if (polje[i][j] == '@') {
        starting_positions.emplace_back(i, j);
      }
      else if (polje[i][j] == 'S') {
        target_positions.emplace_back(i, j);
      }
    }
  }

  auto get_distances = [&](const vector<pair<int, int>> &positions) {
    int res = 0;

    vector<int> min_distances = vector<int>(positions.size(), INT_MAX);
    
    for (int k=0;k < positions.size();k++) {
      int dist = abs(positions[k].first - target_positions[k].first) + abs(positions[k].second - target_positions[k].second);
      min_distances[k] = min(min_distances[k], dist);
    }

    for (const auto &dist : min_distances)
      res = max(res, dist);
    // cout << "distances: " << res << endl;
    return res;
  };

  set<vector<pair<int, int>>> visited;
  // (steps + heuristic, vec(positions))
  priority_queue<tuple<int, vector<pair<int, int>>>> q;
  q.push({ -get_distances(starting_positions), starting_positions });
  while (!q.empty()) {
    auto [steps, positions] = q.top();
    q.pop();

    int distances = get_distances(positions);
    steps = -steps;
    steps = steps - distances;

    // cout << "debug: steps: " << steps <<
    //   "distances: " << distances << endl;

    if (visited.count(positions))
      continue;
    visited.insert(positions);

    if (distances == 0) {
      return steps;
    }

    for (int dir=0;dir < 4;dir++) {
      using namespace directions;
      vector<pair<int, int>> new_positions = positions;
      bool changed = false;
      for (auto &[i, j] : new_positions) {
        int new_i = i + di[dir],
            new_j = j + dj[dir];

        if (new_i < 0 || new_j < 0)
          continue;
        else if (new_i >= polje.size() || new_j >= polje[0].size())
          continue;
        else if (polje[new_i][new_j] == '#')
          continue;

        tie(i, j) = {new_i, new_j};
        changed = true;
      }

      if (changed)
        q.push({ -(steps+1 + get_distances(new_positions)), new_positions });
    }
  }

  throw runtime_error("path not found");
}

int main() {
  freopen("input.txt", "r", stdin);

  vector<string> polje;
  string line;
  ull acc1 = 1,
      acc2 = 1;

  auto print_polje = [&]() {
    for (auto &line : polje)
      cout << line << endl;
  };

  while (getline(cin, line)) {
    if (line == "") {
      acc1 *= solve1(polje);
      acc2 *= solve2(polje);
      polje.clear();
    }
    else {
      polje.push_back(std::move(line));
    }
  }

  acc1 *= solve1(polje);
  acc2 *= solve2(polje);
  polje.clear();
  cout << "part1: " << acc1 << endl;
  cout << "part2: " << acc2 << endl;
  return 0;
}
