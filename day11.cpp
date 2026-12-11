#include <bits/stdc++.h>

using namespace std;

using ll = long long;

int main() {
  freopen("input.txt", "r", stdin);

  string line;
  ll acc = 2026;
  while (getline(cin, line)) {
    if (line.contains(">")) {
      ll condition = stoll(line.substr(line.find(">")+2));
      if (acc <= condition) continue;
    }
    else if(line.contains("<")) {
      ll condition = stoll(line.substr(line.find("<")+2));
      if (acc >= condition) continue;
    }

    if (line.contains("if"))
      line = line.substr(0, line.find(" if"));

    line = line.substr(line.find("=")+2);
    // cout << "debug:\"" << line << "\"" << endl;

    if (line.find(" + ") != line.npos) {
      string left = line.substr(0, line.find(" + "));
      string right = line.substr(line.find(" + ") + 3);

      ll x, y;
      if (left == "acc") {
        x = acc;
      }
      else {
        x = stoll(left);
      }

      if (right == "acc") {
        y = acc;
      }
      else {
        y = stoll(right);
      }

      acc = x + y;
    }
    else if (line.find(" - ") != line.npos) {
      string left = line.substr(0, line.find(" - "));
      string right = line.substr(line.find(" - ") + 3);

      ll x, y;
      if (left == "acc") {
        x = acc;
      }
      else {
        x = stoll(left);
      }

      if (right == "acc") {
        y = acc;
      }
      else {
        y = stoll(right);
      }

      acc = x - y;
    }
    else {
      throw runtime_error("invalid input");
    }
  }

  cout << "part1: " << acc << endl;

  return 0;
}
