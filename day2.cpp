#include <bits/stdc++.h>
#include <cstdio>

using namespace std;

#define NUM_COLORS 6

string chars = "roygbv";
map<char, int> offsets = {
  {'r', 0},
  {'o', 1},
  {'y', 2},
  {'g', 3},
  {'b', 4},
  {'v', 5}
};

void solve1(const string &program) {
  int pos = 0;
  for (const auto &inst : program) {
    char curr = chars[pos % NUM_COLORS];
    // cout << curr << ' ' << inst << endl;
    int delta = (offsets[inst] - offsets[curr] + NUM_COLORS) % NUM_COLORS;
    if (!delta) delta = NUM_COLORS;
    pos += delta;
    // cout << "DEBUG: delta: " << delta << endl;
    // cout << "offsets[pos %  NUM_COLORS] " << offsets[pos % NUM_COLORS] << endl;
  }
  cout << pos << endl;
}

int main () {
  freopen("input.txt", "r", stdin);

  string program;
  cin >> program;
  solve1(program);

  map<char, int> sort_score = {
    {'r', 6},
    {'v', 5},
    {'b', 4},
    {'g', 3},
    {'y', 2},
    {'o', 1}
  };

  sort(program.begin(), program.end(), [&](char c1, char c2){ return sort_score[c1] > sort_score[c2];});
  cout << program << endl;
  solve1(program);

  return 0;
}
