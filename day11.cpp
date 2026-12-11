#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

void update_acc1(ll &acc, const string &in) {
  string line = in;

  if (line.contains(">")) {
    ll condition = stoll(line.substr(line.find(">")+2));
    if (acc <= condition) return;
  }
  else if(line.contains("<")) {
    ll condition = stoll(line.substr(line.find("<")+2));
    if (acc >= condition) return;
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
  return;
}

vector<string> input;

ll calculate_before(const string &line, const ll acc_after) {
  if (line.find(" + ") != line.npos) {
    string left = line.substr(0, line.find(" + "));
    string right = line.substr(line.find(" + ") + 3);

    ll x;
    if (left == "acc") {
      x = stoll(right);
    }
    else {
      x = stoll(left);
    }

    return acc_after - x;
  }
  else if (line.find(" - ") != line.npos) {
    string left = line.substr(0, line.find(" - "));
    string right = line.substr(line.find(" - ") + 3);

    ll x;
    if (left == "acc") {
      x = stoll(right);
      return acc_after + x;
    }
    else {
      x = stoll(left);
      return x - acc_after;
    }
  }
  else {
    throw runtime_error("invalid input");
  }
}

 void merge_ranges(vector<pair<ll, ll>> &ranges) {
  vector<pair<ll, ll>> new_ranges;

  bool changed = true;
  while (changed) {
    changed = false;
    new_ranges = ranges;

    size_t n = ranges.size();
    for (int i=0;i < n;i++) {
      for (int j=i+1;j < n;j++) {
        // x1 -------------- x2
        //         y1  ------------ y2
        //         OR
        //     x1 --------------- x2
        // y1 -----------y2
        const auto &[x1, x2] = ranges[i];
        const auto &[y1, y2] = ranges[j];

        // if (x1 == 415) {
        //   cout << "test: " << x1 << " " << x2 << endl;
        //   cout << "test: " << y1 << " " << y2 << endl;
        //   cout << endl;
        //
        // }

        if (y1 <= x2+1 && y2 >= x2+1 ||
            y1 <= x1+1 && y2 >= x1+1) {
          ll left = min(x1, y1);
          ll right = max(x2, y2);

          new_ranges.erase(find(new_ranges.begin(), new_ranges.end(), make_pair(x1, x2)));
          new_ranges.erase(find(new_ranges.begin(), new_ranges.end(), make_pair(y1, y2)));

          new_ranges.push_back({left, right});

          changed = true;
          break;
        }
      }

      if (changed) break;
    }

    ranges = new_ranges;
  }

  return;
}

ll part2(const vector<string> &input) {
  vector<pair<ll, ll>> ranges;
  ranges.push_back({ 2026ll, 2026ll });

  for (int i=input.size()-1;i >= 0;i--) {
    string line = input[i];
    bool has_condition = false;
    struct {
      bool greater;
      ll x;
    } cond;
    if (line.contains(">")) {
      ll x = stoll(line.substr(line.find(">")+2));
      cond.x = x;
      cond.greater = true;
    }
    else if(line.contains("<")) {
      ll x = stoll(line.substr(line.find("<")+2));
      cond.x = x;
      cond.greater = false;
    }

    if (line.contains("if")) {
      has_condition = true;
      line = line.substr(0, line.find(" if"));
    }

    line = line.substr(line.find("=")+2);
    // cout << "debug:\"" << line << "\"" << endl;

    vector<pair<ll, ll>> new_ranges;
    for (const auto &[acc_min, acc_max] : ranges) {

      ll min_before = calculate_before(line, acc_min);
      ll max_before = calculate_before(line, acc_max);

      tie(min_before, max_before) =
        make_pair(min(min_before, max_before),
                  max(min_before, max_before));

      if (!has_condition) {
        new_ranges.emplace_back(min_before, max_before);
        continue;
      }

      if (cond.greater) {
        ll ret = 0;
        if (min_before > cond.x) {
          new_ranges.emplace_back(min_before, max_before);
        }
        else if (max_before > cond.x) {
          // max_before > cond.x >= min_before
          new_ranges.emplace_back(cond.x+1, max_before);
        }

        if (acc_max <= cond.x) {
          new_ranges.emplace_back(acc_min, acc_max);
        }
        else if (acc_min <= cond.x) {
          // acc_min <= cond.x < acc_max
          new_ranges.emplace_back(acc_min, cond.x);
        }

        continue;
      }
      else {
        ll ret = 0;
        if (max_before < cond.x) {
          new_ranges.emplace_back(min_before, max_before);
        }
        else if (min_before < cond.x) {
          // min_before < cond.x <= max_before
          new_ranges.emplace_back(min_before, cond.x-1);
        }

        if (acc_min >= cond.x) {
          new_ranges.emplace_back(acc_min, acc_max);
        }
        else if (acc_max >= cond.x) {
          // acc_max >= cond.x > acc_min
          new_ranges.emplace_back(cond.x, acc_max);
        }

        continue;
      }
    }

    ranges = new_ranges;
    merge_ranges(ranges);
  }

  // merge_ranges(ranges);

  ll out = 0;
  sort(ranges.begin(), ranges.end());
  for (const auto &[x, y] : ranges) {
    // cout << "range: " << x << " " << y << endl;
    out += y-x+1;
  }
  return out;
}

int main() {
  freopen("input.txt", "r", stdin);

  string line;
  ll acc = 2026;
  while (getline(cin, line)) {
    update_acc1(acc, line);
    input.push_back(line);
  }

  // part1
  cout << "part1: " << acc << endl;

  // part2
  ll sol = part2(input);
  cout << "part2: " << sol << endl;

  // cout << "debug: " << endl;
  // for (const auto &x : visited)
  //   cout << x << ",";
  // cout << endl;

  return 0;
}
