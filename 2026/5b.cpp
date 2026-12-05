/* input
[4] [*9] [6] [/2] [1->9] [*7] [0->9] [oct] [bksp]
*/

#include <algorithm>
#include <bitset>
#include <iostream>
#include <string>
#include <utility>

constexpr int N = 9;
constexpr int MAX_VALUE = 9999;

int press(int button, int val) {
  switch (button) {
  case 0:
    return val * 10 + 4;
  case 1:
    return val * 9;
  case 2:
    return val * 10 + 6;
  case 3:
    return val / 2;
  case 4: {
    auto s = std::to_string(val);
    std::replace(s.begin(), s.end(), val ? '1' : '0', '9');
    return std::stoi(s);
  }
  case 5:
    return val * 7;
  case 6: {
    auto s = std::to_string(val);
    std::replace(s.begin(), s.end(), '0', '9');
    return std::stoi(s);
  }
  case 7: {
    if (!val) {
      return 0;
    }
    std::string s;
    while (val) {
      s.insert(s.begin(), (val % 8) + '0');
      val /= 8;
    }
    return std::stoi(s);
  }
  case 8:
    return val / 10;
  }
  std::unreachable();
}

void search(int val, std::bitset<MAX_VALUE + 1> &vis, long long &res) {
  if (val > MAX_VALUE || vis[val]) {
    return;
  }
  vis.set(val);
  res += val;
  for (int i = 0; i < N; ++i) {
    search(press(i, val), vis, res);
  }
  return;
}

int main() {
  std::bitset<MAX_VALUE + 1> vis;
  long long res = 0;
  for (int i = 0; i < N; ++i) {
    search(press(i, 0), vis, res);
  }
  std::cout << res << '\n';
}
