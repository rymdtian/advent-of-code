#include <algorithm>
#include <cassert>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
  int n;
  std::unordered_map<int, int> mp;
  while (std::cin >> n) {
    ++mp[n];
  }
  std::vector<std::pair<int, int>> v(mp.begin(), mp.end());
  std::sort(v.begin(), v.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });
  assert(v.size() >= 3);
  std::cout << 1LL * v[0].first * v[1].first * v[2].first << '\n';
}
