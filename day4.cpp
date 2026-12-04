#include <bits/stdc++.h>

using namespace std;

int main() {
  freopen("input.txt", "r", stdin);

  string barcode; size_t ans = 0;
  while (cin >> barcode) {
    size_t start = barcode.find_first_not_of('?');

    if (start >= barcode.size()) {
      ans += 1;
      continue;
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
        cout << "barcode: " << barcode << endl;
        cout << "inst: " << inst << endl;
        ans += s;
        break;
      }
    }

  }

  cout << "part1: " << ans << endl;

  return 0;
}
