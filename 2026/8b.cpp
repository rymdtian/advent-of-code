#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <ranges>
#include <string_view>

constexpr std::string_view kSeed{"bvkfpthd"};
constexpr uint64_t kStart = 100000000000000 + 1392;
constexpr int kLength = 16;

constexpr auto length_after(uint64_t n) -> uint64_t {
  return kSeed.size() + n * (n + 1) / 2;
}

constexpr auto operation_at(uint64_t index) -> uint64_t {
  uint64_t hi = 1;
  while (length_after(hi) <= index) {
    hi *= 2;
  }
  const auto space = std::views::iota(hi / 2 + 1, hi + 1);
  return *std::ranges::upper_bound(space, index, {}, length_after);
}

constexpr auto char_at(uint64_t index) -> char {
  if (index < kSeed.size()) {
    return kSeed[index];
  }
  const auto op = operation_at(index);
  const auto prev = length_after(op - 1);
  return char_at(2 * op - 2 - (index - prev));
}

consteval auto solve() -> std::array<char, kLength> {
  std::array<char, kLength> res{};
  for (int i = 0; i < kLength; ++i) {
    res[i] = char_at(kStart + i - 1);
  }
  return res;
}

auto main() -> int {
  constexpr auto res = solve();
  std::cout << std::string_view(res.data(), res.size()) << '\n';
}
