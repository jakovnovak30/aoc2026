#include <algorithm>
#include <bits/stdc++.h>
#include <cstdio>

using namespace std;

int main() {
  freopen("example.txt", "r", stdin);

  map<int, int> freq;
  int num;
  while (cin >> num) {
    freq[num]++;
  }

  vector<int> most_common(3);
  for (int i=0;i < 3;i++) { 
    auto lambda = [&](pair<int, int> p1, pair<int, int> p2) { return p1.second < p2.second; };
    auto [x, f_x] = *max_element(freq.begin(), freq.end(), lambda);
    freq.erase(x);
    most_common[i] = x;
    cout << x << endl;
  }

  cout << most_common[0] * most_common[1] * most_common[2] << endl;

  vector<int> least_common(3);
  for (int i=0;i < 3;i++) { 
    auto lambda = [&](pair<int, int> p1, pair<int, int> p2) { return p1.second < p2.second; };
    auto [x, f_x] = *min_element(freq.begin(), freq.end(), lambda);
    freq.erase(x);
    least_common[i] = x;
    cout << x << endl;
  }

  cout << least_common[0] * least_common[1] * least_common[2] << endl;

  return 0;
}
