#include <iostream>
#include <string>

int main() {
  int res = 0;
  std::string s;
  while (std::cin >> s) {
    for (int cur = 1; cur <= s.length(); ++cur) {
      bool valid_cur = true;
      for (int i = 0; i < cur; ++i) {
        bool good = true;
        char prev = s[i];
        for (int j = i + cur; j < s.length(); j += cur) {
          if (s[j] == '?') {
            continue;
          }
          if (s[j] != prev) {
            if (prev == '?') {
              prev = s[j];
              continue;
            }
            good = false;
            break;
          }
        }
        if (!good) {
          valid_cur = false;
          break;
        }
      }
      if (valid_cur) {
        res += cur;
        break;
      }
    }
  }
  std::cout << res << '\n';
}
