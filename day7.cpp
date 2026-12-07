#include <bits/stdc++.h>

using namespace std;

map<string, pair<int, int>> locations;
map<string, vector<tuple<string, string, string>>> between_wq;
map<string, vector<tuple<string, int, int>>> from_wq;

vector<tuple<string, string, string>> between_inst;
vector<tuple<string, string, int, int>> from_inst;

pair<int, int> operator+(const pair<int,int> &p1, const pair<int, int> &p2) {
  return { p1.first + p2.first, p1.second + p2.second };
}
pair<int, int> operator-(const pair<int,int> &p1, const pair<int, int> &p2) {
  return { p1.first - p2.first, p1.second - p2.second };
}
pair<int, int> operator/(const pair<int, int> &p, const int &x) {
  return { p.first / x, p.second / x };
}
pair<int, int> operator*(const pair<int, int> &p, const int &x) {
  return { p.first * x, p.second * x };
}
std::ostream& operator<<(std::ostream& os, const pair<int, int>& p) {
  os << "{ " << p.first << "," << p.second << " }";
  return os;
}

void check_waiting(string just_updated) {
  for (const auto &[key, loc1, loc2] : between_wq[just_updated]) {
    if (locations.find(loc1) == locations.end() ||
        locations.find(loc2) == locations.end())
      continue;

    locations[key] = (locations[loc1] + locations[loc2]) / 2;
    check_waiting(key);
  }
  between_wq[just_updated].clear();

  for (const auto &[key, dx, dy] : from_wq[just_updated]) {
    locations[key] = locations[just_updated] + make_pair(dx, dy);
    check_waiting(key);
  }
  from_wq[just_updated].clear();

  return;
}

int main() {
  freopen("input.txt", "r", stdin);

  string line;
  while (getline(cin, line)) {
    string key = line.substr(0, line.find_first_of(" "));
    line = line.substr(line.find_first_of("is ")+4);
    if (line.contains("at")) {
      line = line.substr(3);
      int x = stoi(line.substr(0, line.find_first_of(",")));
      int y = stoi(line.substr(line.find_first_of(",")+1));
      locations[key] = { x, y };

      check_waiting(key);
    }
    else if (line.contains("between")) {
      line = line.substr(line.find_first_not_of("between "));

      string loc1 = line.substr(0, line.find_first_of(" "));
      string loc2 = line.substr(line.find_last_of(" ") + 1);

      between_inst.emplace_back(key, loc1, loc2);

      if (locations.find(loc1) == locations.end() ||
          locations.find(loc2) == locations.end()) {
        if (locations.find(loc1) == locations.end())
          between_wq[loc1].emplace_back(key, loc1, loc2);
        if (locations.find(loc2) == locations.end())
          between_wq[loc2].emplace_back(key, loc1, loc2);
      }
      else {
        locations[key] = (locations[loc1] + locations[loc2]) / 2;

        check_waiting(key);
      }
    }
    else if (line.contains("from")) {
      int dx = stoi(line.substr(0, line.find_first_of(",")));
      int dy = stoi(line.substr(line.find_first_of(",")+1,
            line.find_first_of(" ") - line.find_first_of(",")));

      string from_loc = line.substr(line.find_last_of(" ")+1);

      from_inst.emplace_back(key, from_loc, dx, dy);

      if (locations.find(from_loc) == locations.end()) {
        from_wq[from_loc].emplace_back(key, dx, dy);
      }
      else {
        locations[key] = locations[from_loc] + make_pair(dx, dy);
        check_waiting(key);
      }
    }
    else {
      cerr << "cannot parse line: " << line << endl;
      return 1;
    }
  }

  cout << "part1: " << locations["SHOVEL"] << endl;

  return 0;
}
