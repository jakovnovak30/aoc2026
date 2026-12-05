#include <bits/stdc++.h>
#include <numeric>
#include <string>

using namespace std;
using ull = unsigned long long;

ull get_next(const ull state, string cmd)  {
  if (cmd == "oct") {
    stringstream ss;
    ss << oct << state;
    return stoull(ss.str());
  }
  if (cmd == "bksp") {
    return state / 10;
  }

  if (cmd[1] == '-' && cmd[2] == '>') {
    string curr = to_string(state);
    for (auto &c : curr) {
      if (c == cmd[0]) c = cmd[3];
    }
    return stoull(curr);
  }
  else if (isdigit(cmd[0])) {
    ull x = stoull(cmd);
    return state * 10 + x;
  }
  else if (cmd[0] == '*') {
    ull x = stoull(cmd.substr(1));
    return state * x;
  }
  else if (cmd[0] == '/') {
    ull x = stoull(cmd.substr(1));
    return state / x;
  }
  else {
    throw std::runtime_error("invalid command: cannot parse");
  }
}

int main() {
  freopen("input.txt", "r", stdin);

  string cmd;
  ull acc = 0;

  vector<string> buttons;
  while (cin >> cmd) {
    cmd = cmd.substr(cmd.find_first_not_of('['), cmd.size()-2);
    buttons.push_back(cmd);
  }
  size_t n = buttons.size();

  // part1
  set<ull> unique;
  for (int i=0;i < n;i++) {
    for (int j=0;j < n;j++) {
      for (int k=0;k < n;k++) {
        ull acc = 0;
        acc = get_next(acc, buttons[i]);
        acc = get_next(acc, buttons[j]);
        acc = get_next(acc, buttons[k]);

        // if (!unique.count(acc)) {
        //   cout << "got: " << acc << " with: " << 
        //     buttons[i] << " " <<
        //     buttons[j] << " " <<
        //     buttons[k] << endl;
        //
        // }
        unique.insert(acc);
      }
    }
  }

  ull sum = reduce(unique.begin(), unique.end());
  cout << "part1: " << sum << endl;

  // part2
  queue<ull> q;
  q.push(0);
  unique.clear();
  while (!q.empty()) {
    ull state = q.front();
    q.pop();

    if (unique.count(state)) {
      continue;
    }
    unique.insert(state);

    for (int i=0;i < n;i++) {
      ull next = get_next(state, buttons[i]);
      if (next < 10000) q.push(next);
    }
  }
  cout << "part2: " << reduce(unique.begin(), unique.end()) << endl;

  return 0;
}
