#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>

constexpr std::string_view kSeed{"bvkfpthd"};
constexpr int kStart = 1392;
constexpr int kLength = 16;

int main() {
  std::string s{kSeed};
  int n = 1;
  while (s.size() < kStart + kLength - 1) {
    auto size = s.size();
    s.append(s, n - 1, n);
    std::reverse(s.begin() + size, s.end());
    ++n;
  }
  std::cout << s.substr(kStart - 1, kLength) << '\n';
}
