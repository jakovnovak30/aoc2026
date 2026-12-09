#include <bits/stdc++.h>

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

bool check_obstructed(const vector<string> &polje, int i, int j, Direction dir) {
  i = i + dy[dir];
  j = j + dx[dir];

  if (i < 0 || i >= polje.size()
      || j < 0 || j >= polje[0].size())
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

int main() {
  freopen("input.txt", "r", stdin);

  vector<string> input;
  string line;
  while (cin >> line) {
    input.push_back(std::move(line));
  }

  size_t n = input.size(),
         m = input[0].size();

  vector<vector<bool>> visited(n, vector<bool>(m, false));

  vector<string> polje = input;

  bool changed = true;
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

  // for (const auto &line : polje) {
  //   cout << line << endl;
  // }

  cout << "part1: " << calculate_microseconds(polje) << endl;

  return 0;
}
