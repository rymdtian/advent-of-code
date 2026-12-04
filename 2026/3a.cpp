#include <array>
#include <iostream>
#include <string>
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
      for (int k = j + 1; k < M; ++k) {
        if (v[i][k] != '#') {
          continue;
        }
        auto dist = k - j;
        if (i + dist < N && v[i + dist][j] == '#' && v[i + dist][k] == '#') {
          ++res;
        }
      }
    }
  }
  std::cout << res << '\n';
}
