#include <cmath>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

constexpr std::pair<int, int> ID_1 = {47, 30};
constexpr std::pair<int, int> ID_2 = {29, 59};

std::unordered_map<int, int>
bfs(std::unordered_map<int, std::unordered_set<int>> mp, int root) {
  std::unordered_map<int, int> dists;
  std::queue<int> q;
  dists[root] = 0;
  q.push(root);
  while (!q.empty()) {
    auto x = q.front();
    q.pop();
    for (auto y : mp[x]) {
      if (dists.contains(y)) {
        continue;
      }
      dists[y] = dists[x] + 1;
      q.push(y);
    }
  }
  return dists;
}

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
  std::vector<int> corners;
  corners.reserve(4);
  for (const auto &[x, adj] : mp) {
    if (adj.size() == 2) {
      corners.push_back(x);
    }
  }
  auto da = bfs(mp, corners[0]);
  auto c = da[corners[1]] < da[corners[2]] ? corners[1] : corners[2];
  auto l = da[c];
  auto db = bfs(mp, c);
  std::vector<int> rel(4);

  auto coords = [&](int point) -> std::pair<int, int> {
    return {(da[point] - db[point] + l) / 2, (da[point] + db[point] - l) / 2};
  };

  auto displacement = [](auto x, auto y) -> decltype(x) {
    return {x.first - y.first, x.second - y.second};
  };

  auto id_1 = coords(1);
  auto id_2 = coords(2);
  auto expected = displacement(ID_1, ID_2);
  auto actual = displacement(id_1, id_2);
  bool swap = std::abs(actual.first) != std::abs(expected.first);
  if (swap) {
    std::swap(actual.first, actual.second);
  }
  std::pair<int, int> negate = {actual.first == expected.first ? 1 : -1,
                                actual.second == expected.second ? 1 : -1};
  if (swap) {
    std::swap(id_1.first, id_1.second);
  }
  id_1.first *= negate.first;
  id_1.second *= negate.second;
  auto offset = displacement(ID_1, id_1);
  auto res = coords(2026);
  if (swap) {
    std::swap(res.first, res.second);
  }
  res.first *= negate.first;
  res.second *= negate.second;
  res.first += offset.first;
  res.second += offset.second;
  std::cout << res.first << ',' << res.second << '\n';
}
