#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>

int main() {
  std::string s;
  std::unordered_map<int, std::unordered_set<int>> mp;
  while (std::cin >> s) {
    auto idx = s.find('-');
    auto x = std::stoi(s.substr(0, idx));
    s = s.substr(idx + 1);
    while ((idx = s.find(',')) != std::string::npos) {
      auto y = std::stoi(s.substr(0, idx));
      mp[x].insert(y);
      mp[y].insert(x);
      s = s.substr(idx + 1);
    }
    auto y = std::stoi(s);
    mp[x].insert(y);
    mp[y].insert(x);
  }
  std::queue<int> q;
  std::unordered_set<int> vis;
  for (const auto &[x, adj] : mp) {
    if (adj.size() < 4) {
      q.push(x);
      vis.insert(x);
    }
  }
  int res = 0;
  while (!q.empty()) {
    auto x = q.front();
    q.pop();
    res = x;
    for (auto y : mp[x]) {
      if (!vis.contains(y)) {
        vis.insert(y);
        q.push(y);
      }
    }
  }
  std::cout << res << '\n';
}
