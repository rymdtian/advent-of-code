/* input
[4] [*9] [6] [/2] [1->9] [*7] [0->9] [oct] [bksp]
*/

#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_set>
#include <utility>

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
  case 8: {
    if (!val) {
      return 0;
    }
    auto s = std::to_string(val);
    s.pop_back();
    return s.empty() ? 0 : std::stoi(s);
  }
  }
  std::unreachable();
}

int main() {
  constexpr int N = 9;
  std::unordered_set<int> st;
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < N; ++j) {
      for (int k = 0; k < N; ++k) {
        auto x = press(i, 0);
        auto y = press(j, x);
        auto z = press(k, y);
        st.insert(x);
        st.insert(y);
        st.insert(z);
      }
    }
  }
  std::cout << std::accumulate(st.begin(), st.end(), 0) << '\n';
}
