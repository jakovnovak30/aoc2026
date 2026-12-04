#include <bits/stdc++.h>
#include <cstdio>

using namespace std;

size_t get_ans (string barcode) {
  size_t start = barcode.find_first_not_of('?');

  if (start >= barcode.size()) {
    return 1;
  }

  for (size_t s = 1;s <= barcode.size();s++) {
    string inst = barcode.substr(0, s);
    bool good = true;
    for (size_t offset=s;offset < barcode.size();offset++) {
      size_t inst_pos = offset % s;
      if (inst[inst_pos] != barcode[offset] &&
          inst[inst_pos] == '?') {
        inst[inst_pos] = barcode[offset];
      }
      else if (barcode[offset] == '?' ||
          barcode[offset] == inst[inst_pos]) {
        continue;
      }
      else {
        good = false;
        break;
      }
    }

    if (good) {
      // cout << "barcode: " << barcode << endl;
      // cout << "inst: " << inst << endl;
      return s;
    }
  }

  return 0;
}

int main() {
  freopen("input.txt", "r", stdin);

  // part1
  string barcode; size_t ans = 0;
  while (cin >> barcode) {
    ans += get_ans(barcode);
  }
  cout << "part1: " << ans << endl;

  // part2
  freopen("input.txt", "r", stdin);
  cin.clear();

  barcode = "";
  string line; 
  while (cin >> line) {
    if (line[line.size()-1] == '\n')
      line = line.substr(0, line.size()-1);

    barcode += line;
  }
  //cout << "part2 barcode: " << barcode << endl;
  cout << "part2: " << get_ans(barcode) << endl;


  return 0;
}
