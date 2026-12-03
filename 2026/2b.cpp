#include <array>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>

int to_int(char c) {
  switch (c) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  }
  std::unreachable();
}

int main() {
  std::string s;
  std::cin >> s;
  std::unordered_map<char, int> mp;
  for (const auto &c : s) {
    ++mp[c];
  }
  std::string program;
  program.append(mp['r'], 'r');
  program.append(mp['v'], 'v');
  program.append(mp['b'], 'b');
  program.append(mp['g'], 'g');
  program.append(mp['y'], 'y');
  program.append(mp['o'], 'o');
  int res = 0;
  int prev = 0;
  for (const auto &c : program) {
    int x = to_int(c);
    if (x > prev) {
      res += x - prev;
    } else {
      res += x - prev + 6;
    }
    prev = x;
  }
  std::cout << res << '\n';
}
