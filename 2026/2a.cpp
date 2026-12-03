#include <array>
#include <iostream>
#include <string>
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
  int res = 0;
  int prev = 0;
  for (const auto &c : s) {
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
