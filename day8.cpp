#include <bits/stdc++.h>

using namespace std;

#define LAST_WORD(str) (str.substr(str.find_last_of(' ')+1))
 
int main() {
  freopen("input.txt", "r", stdin);

  string line, seed;
  uint start, len;

  getline(cin, line);
  seed = LAST_WORD(line);
  getline(cin, line);
  start = stoi(LAST_WORD(line));
  getline(cin, line);
  len = stoi(LAST_WORD(line));

  uint step = 1,
       pos = 0;
  string password = seed;
  while (password.length() < start + len) {

    for (int i=0;pos <= start + len && i < step;i++) {
      password += password[pos + step - i - 1];
    }

    // cout << "step " << step << " res: " << password << endl;
    pos++;
    step++;
  }
  cout << password.substr(start-1, len) << endl;

  return 0;
}
