#include <array>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
  std::vector<std::string> v;
  std::string s;
  while (std::cin >> s) {
    v.push_back(s);
  }
  int N = v.size();
  int M = v[0].size();
  int res = 0;
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < M; ++j) {
      if (v[i][j] != '#') {
        continue;
      }
      for (int di = 0; i + di < N; ++di) {
        for (int dj = 1; j + dj < M; ++dj) {
          std::array<std::pair<int, int>, 3> points = {
              {{i + di, j + dj}, {i + di + dj, j + dj - di}, {i + dj, j - di}}};
          bool is_square = true;
          for (const auto [pi, pj] : points) {
            if (pi < 0 || pi >= N || pj < 0 || pj >= M) {
              is_square = false;
              break;
            }
            if (v[pi][pj] != '#') {
              is_square = false;
              break;
            }
          }
          if (is_square) {
            ++res;
          }
        }
      }
    }
  }
  std::cout << res << '\n';
}
