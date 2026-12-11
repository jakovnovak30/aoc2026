#include <bits/stdc++.h>
#include <cassert>
#include <stdexcept>

using namespace std;

using ull = unsigned long long;

enum Direction {
  UP=0,
  DOWN=1,
  LEFT=2,
  RIGHT=3
};
int dx[4] = {  0, 0, -1, 1 };
int dy[4] = { -1, 1,  0, 0 };

bool check_obstructed(const vector<string> &polje, int i, int j) {
  if (i < 0 || i >= polje.size()
      || j < 0 || j >= polje[0].size())
    return true;

  if (polje[i][j] == '#')
    return true;

  return false;
}

bool check_obstructed(const vector<string> &polje, int i, int j, Direction dir) {
  size_t n = polje.size(),
         m = polje[0].size();

  i = i + dy[dir];
  j = j + dx[dir];

  if (i < 0 || i >= n
      || j < 0 || j >= m)
    return true;

  if (polje[i][j] == '#')
    return true;
  if (polje[i][j] == '.')
    return false;

  if (polje[i][j] == 'F') {
    return dir == RIGHT || dir == DOWN;
  }
  else if (polje[i][j] == '7') {
    return dir == LEFT || dir == DOWN;
  }
  else if (polje[i][j] == 'J') {
    return dir == LEFT || dir == UP;
  }
  else if (polje[i][j] == 'L') {
    return dir == RIGHT || dir == UP;
  }
  else if (polje[i][j] == '-') {
    return dir == UP || dir == DOWN;
  }
  else if (polje[i][j] == '|') {

    return dir == LEFT || dir == RIGHT;
  }

  return false;
}

bool is_known(const vector<string> &polje, int i, int j, Direction dir) {
  i = i + dy[dir];
  j = j + dx[dir];

  if (i < 0 || i >= polje.size()
      || j < 0 || j >= polje[0].size())
    return false;

  return polje[i][j] != '.';
}

ull calculate_microseconds(const vector<string> &polje) {
  ull cost = 0;
  for (int i=0;i < polje.size();i++) {
    for (int j=0;j < polje[i].size();j++) {
      ull pos_factor = 1 + i + j*1000ull;

      map<char, int> cost_map = {
            {'|' , 2 },
            {'-' , 3 },
            {'F' , 5 },
            {'7' , 7 },
            {'L' , 11},
            {'J' , 13}
      };

      if (polje[i][j] != '.' && polje[i][j] != '#')
        cost += pos_factor * cost_map[polje[i][j]];
    }
  }

  return cost;
}


inline pair<int, int> move_to(const vector<string> &polje, const pair<int, int> &loc, Direction dir) {
  if (check_obstructed(polje, loc.first, loc.second, dir))
    return {-1,-1};

  return { loc.first + dy[dir], loc.second + dx[dir] };
}

bool part1(vector<string> &polje) {
  bool changed = true,
       changed_once = false;
  size_t n = polje.size(),
         m = polje.size();

  while (changed) {
    changed = false;

    for (int i=0;i < n;i++) {
      for (int j=0;j < m;j++) {
        if (polje[i][j] != '.') {
          continue;
        }

        // connecting two known pieces
        //
        // UP=0,
        // DOWN=1,
        // LEFT=2,
        // RIGHT=3
        vector<Direction> valid_dirs;
        for (int k=0;k < 4;k++) {
          if (is_known(polje, i, j, (Direction) k) &&
            !check_obstructed(polje, i, j, (Direction) k))
          {
            valid_dirs.push_back((Direction) k);
          }
        }

        if (valid_dirs.size() == 2) {
          if (valid_dirs[0] == UP && valid_dirs[1] == DOWN) {
            polje[i][j] = '|';
          }
          else if (valid_dirs[0] == LEFT && valid_dirs[1] == RIGHT) {
            polje[i][j] = '-';
          }
          else if (valid_dirs[0] == UP && valid_dirs[1] == RIGHT) {
            polje[i][j] = 'L';
          }
          else if (valid_dirs[0] == UP && valid_dirs[1] == LEFT) {
            polje[i][j] = 'J';
          }
          else if (valid_dirs[0] == DOWN && valid_dirs[1] == LEFT) {
            polje[i][j] = '7';
          }
          else if (valid_dirs[0] == DOWN && valid_dirs[1] == RIGHT) {
            polje[i][j] = 'F';
          }

          changed = true;
          changed_once = true;
        }

        // corner pieces
        // need to be obstructed from two sides
        int ctr = 0;
        for (int k=0;k < 4;k++) {
          ctr += check_obstructed(polje, i, j, (Direction) k);
        }

        if (ctr != 2) continue;

        if (check_obstructed(polje, i, j, UP) &&
            check_obstructed(polje, i, j, LEFT)) {
          polje[i][j] = 'F';
        }
        else if (check_obstructed(polje, i, j, DOWN) &&
                 check_obstructed(polje, i, j, LEFT)) {
          polje[i][j] = 'L';
        }
        else if (check_obstructed(polje, i, j, UP) &&
                 check_obstructed(polje, i, j, RIGHT)) {
          polje[i][j] = '7';
        }
        else if (check_obstructed(polje, i, j, RIGHT) &&
                 check_obstructed(polje, i, j, DOWN)) {
          polje[i][j] = 'J';
        }
        else if (check_obstructed(polje, i, j, RIGHT) &&
                 check_obstructed(polje, i, j, LEFT)) {
          polje[i][j] = '|';
        }
        else if (check_obstructed(polje, i, j, UP) &&
                 check_obstructed(polje, i, j, DOWN)) {
          polje[i][j] = '-';
        }

        changed = true;
      }
    }
  }

  return changed_once;
}

bool closed_loop(const vector<string> &polje,
    const int start_i, const int start_j, Direction dir)
{
  size_t n = polje.size(),
         m = polje[0].size();

  queue<tuple<int, int, Direction>> q;
  q.push({ start_i, start_j, dir });

  // tolerate if it's the last one
  for (int i=0;i < n;i++) {
    for (int j=0;j < m;j++) {
      if (polje[i][j] == '.') goto found_dot;
    }
  }
  return false;
found_dot:

  while (!q.empty()) {
    auto [i, j, last_dir] = q.front();
    q.pop();

    if (check_obstructed(polje, i, j, last_dir))
      return true;
    
    i = i + dy[last_dir];
    j = j + dx[last_dir];

    if (i == start_i && j == start_j)
      return true;

    if (polje[i][j] == '.') {
      return false;
    }
    else if (polje[i][j] == 'F') {
      if (last_dir == LEFT) q.push({i, j, DOWN});
      else if (last_dir == UP) q.push({i, j, RIGHT});
    }
    else if (polje[i][j] == '7') {
      if (last_dir == RIGHT) q.push({i, j, DOWN});
      else if (last_dir == UP) q.push({i, j, LEFT});
    }
    else if (polje[i][j] == 'L') {
      if (last_dir == DOWN) q.push({i, j, RIGHT});
      else if (last_dir == LEFT) q.push({i, j, UP});
    }
    else if (polje[i][j] == 'J') {
      if (last_dir == RIGHT) q.push({i, j, UP});
      else if (last_dir == DOWN) q.push({i, j, LEFT});
    }
    else if (polje[i][j] == '|') {
      if (last_dir == DOWN) q.push({i, j, DOWN});
      else if (last_dir == UP) q.push({i, j, UP});
    }
    else if (polje[i][j] == '-') {
      if (last_dir == LEFT) q.push({i, j, LEFT});
      else if (last_dir == RIGHT) q.push({i, j, RIGHT});
    }
    else {
      throw runtime_error("invalid state");
    }
  }

  return false;
}

bool valid_state(const vector<string> &polje) {
  size_t n = polje.size(),
         m = polje[0].size();

  for (int i=0;i < n;i++) {
    for (int j=0;j < m;j++) {
      if (polje[i][j] == 'F') {
        if (check_obstructed(polje, i, j, RIGHT) ||
            check_obstructed(polje, i, j, DOWN))
          return false;
      }
      else if (polje[i][j] == 'L') {
        if (check_obstructed(polje, i, j, RIGHT) ||
            check_obstructed(polje, i, j, UP))
          return false;
      }
      else if (polje[i][j] == '7') {
        if (check_obstructed(polje, i, j, LEFT) ||
            check_obstructed(polje, i, j, DOWN))
          return false;
      }
      else if (polje[i][j] == 'J') {
        if (check_obstructed(polje, i, j, UP) ||
            check_obstructed(polje, i, j, LEFT))
          return false;
      }
      else if (polje[i][j] == '|') {
        if (check_obstructed(polje, i, j, UP) ||
            check_obstructed(polje, i, j, DOWN))
          return false;
      }
      else if (polje[i][j] == '-') {
        if (check_obstructed(polje, i, j, RIGHT) ||
            check_obstructed(polje, i, j, LEFT))
          return false;
      }
    }
  }

  return true;
}

bool part2(vector<string> &polje) {
  size_t n = polje.size(),
         m = polje[0].size();

  int i,j;
  for (i=0;i < n;i++) {
    for (j=0;j < m;j++) {
      if (polje[i][j] == '.') {
        goto found_dot;
      }
    }
  }
  return true;
found_dot:

  vector<Direction> possible_dirs;
  for (int dir=0;dir < 4;dir++) {
    if (!check_obstructed(polje, i, j, (Direction)dir)) {
      possible_dirs.push_back((Direction)dir);
    }
  }
  if (possible_dirs.size() < 2) return false;

  for (auto it1 = possible_dirs.begin(); it1 != possible_dirs.end();it1++)
  {
    for (auto it2 = it1+1; it2 != possible_dirs.end();it2++)
    {
      Direction dir1 = *it1,
                dir2 = *it2;

      // UP=0,
      // DOWN=1,
      // LEFT=2,
      // RIGHT=3
      if (dir1 == UP) {
        if (dir2 == LEFT) polje[i][j] = 'J';
        else if (dir2 == RIGHT) polje[i][j] = 'L';
        else if (dir2 == DOWN) polje[i][j] = '|';
      }
      else if (dir1 == DOWN) {
        if (dir2 == LEFT) polje[i][j] = '7';
        else if (dir2 == RIGHT) polje[i][j] = 'F';
        else if (dir2 == UP) polje[i][j] = '|';
      }
      else if (dir1 == LEFT) {
        if (dir2 == UP) polje[i][j] = 'J';
        else if (dir2 == DOWN) polje[i][j] = '7';
        else if (dir2 == RIGHT) polje[i][j] = '-';
      }
      else if (dir1 == RIGHT) {
        if (dir2 == LEFT) polje[i][j] = '-';
        else if (dir2 == UP) polje[i][j] = 'L';
        else if (dir2 == DOWN) polje[i][j] = 'F';
      }

      // check for local loop
      if (closed_loop(polje, i, j, dir1) ||
          closed_loop(polje, i, j, dir2) ||
          !valid_state(polje)) {
        continue;
      }

      if (part2(polje)) return true;
    }
  }

  polje[i][j] = '.';
  return false;
}

int main() {
  freopen("input2.txt", "r", stdin);

  vector<string> polje;
  string line;
  while (cin >> line) {
    polje.push_back(std::move(line));
  }

  size_t n = polje.size(),
         m = polje[0].size();

  part1(polje);
  cout << "part1: " << calculate_microseconds(polje) << endl;

  // part 2
  pair<int, int> start;
  for (int i=0;i < n;i++) {
    for (int j=0;j < m;j++) {
      if (polje[i][j] != '.') {
        start = { i, j };
        goto break_loop;
      }
    }
  }
break_loop:

  vector<vector<bool>> visited(n, vector<bool>(m));
  for (int i=0;i < n;i++) {
    for (int j=0;j < m;j++) {
      if (polje[i][j] == '#') {
        visited[i][j] = true;
      }
      else {
        visited[i][j] = false;
      }
    }
  }

  // cout << backtrack(polje, start, visited) << endl;
  cout << part2(polje) << endl;

  // for (auto &line : polje)
  //   cout << line << endl;
  cout << "part2: " << calculate_microseconds(polje) << endl;

  return 0;
}
