#include <bits/stdc++.h>

using namespace std;

#define LAST_WORD(str) (str.substr(str.find_last_of(' ')+1))

string seed;

char get_char_at(size_t pos);

char get_char_at(size_t step, size_t offset) {
  // cout << "called with " << step << " and " << offset << endl;

  if (2*step-1 - offset < seed.length()) {
    size_t index = 2*step-1-offset;
    // cout << "index: " << index << " value: " << seed[index] << endl;
    return seed[index];
  }

  return get_char_at(2 * step - offset);
}

char get_char_at(size_t pos) {
  size_t i;
  for (i=1;i*(i+1)/2 < pos-seed.length();i++) continue;

  size_t offset = pos-seed.length() - (i*(i-1)/2);
  // cout << pos << " is evaluated at " << i << " iteration and offset"
  //   << offset << "\n";

  return get_char_at(i, offset);
}
 
int main() {
  freopen("input.txt", "r", stdin);

  string line;
  size_t start, len;

  getline(cin, line);
  seed = LAST_WORD(line);
  getline(cin, line);
  start = stoi(LAST_WORD(line));
  getline(cin, line);
  len = stoi(LAST_WORD(line));

  // part1
  size_t step = 1,
         pos = 0;
  string password = seed;
  while (password.length() < start+len) {

    for (int i=0;pos <= start + len && i < step;i++) {
      password += password[pos + step - i - 1];
    }

    // cout << "step " << step << " res: " << password << endl;
    pos++;
    step++;
  }
  cout << "part1: " << password.substr(start-1, len) << endl;

  // part2

  start += 100000000000000;
  string out="";
  for (size_t pos=start;pos < start+len;pos++) {
    out += get_char_at(pos);
  }
  cout << "part2: " << out << endl;

  return 0;
}
