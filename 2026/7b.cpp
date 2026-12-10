#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

enum class InstructionT {
  kAt,
  kBetween,
  kFrom,
};

struct Instruction {
  InstructionT type;
  int id;
  int a;
  int b;
  int c;
};

using LocMap = std::unordered_map<std::string, int>;
using Instructions = std::vector<Instruction>;
using Matrix = std::vector<std::vector<double>>;

auto build_instructions() -> std::pair<LocMap, Instructions> {
  std::pair<LocMap, Instructions> result;
  auto &[mp, insts] = result;
  std::string input;
  while (std::getline(std::cin, input)) {
    constexpr std::string_view kIs{" is "};
    auto idx = input.find(kIs);
    std::string loc{input.substr(0, idx)};
    input = input.substr(idx + kIs.size());
    if (!mp.contains(loc)) {
      mp[loc] = mp.size();
    }
    int id = mp[loc];
    if (input[0] == 'a') {
      constexpr std::string_view kAt{"at "};
      input = input.substr(kAt.size());
      auto comma_idx = input.find(',');
      insts.push_back({InstructionT::kAt, id,
                       std::stoi(input.substr(0, comma_idx)),
                       std::stoi(input.substr(comma_idx + 1))});
    } else if (input[0] == 'b') {
      constexpr std::string_view kBetween{"between "};
      constexpr std::string_view kAnd{" and "};
      input = input.substr(kBetween.size());
      auto and_idx = input.find(kAnd);
      std::string first{input.substr(0, and_idx)};
      std::string second{input.substr(and_idx + kAnd.size())};
      if (!mp.contains(first)) {
        mp[first] = mp.size();
      }
      if (!mp.contains(second)) {
        mp[second] = mp.size();
      }
      insts.push_back({InstructionT::kBetween, id, mp[first], mp[second]});
    } else {
      constexpr std::string_view kFrom{" from "};
      auto comma_idx = input.find(',');
      int first = std::stoi(input.substr(0, comma_idx));
      input = input.substr(comma_idx + 1);
      auto from_idx = input.find(kFrom);
      int second = std::stoi(input.substr(0, from_idx));
      std::string other{input.substr(from_idx + kFrom.size())};
      if (!mp.contains(other)) {
        mp[other] = mp.size();
      }
      int other_id = mp[other];
      insts.push_back({InstructionT::kFrom, id, other_id, first, second});
    }
  }
  return result;
}

auto build_matrix(const LocMap &mp, const Instructions &insts) -> Matrix {
  const auto N = mp.size();
  Matrix result(insts.size(), std::vector<double>(N + 2));
  for (int i = 0; i < insts.size(); ++i) {
    const auto &inst = insts[i];
    auto &row = result[i];
    switch (inst.type) {
    case (InstructionT::kAt): {
      ++row[inst.id];
      row[N] += inst.a;
      row[N + 1] += inst.b;
      break;
    }
    case (InstructionT::kBetween): {
      row[inst.id] += 2;
      --row[inst.a];
      --row[inst.b];
      break;
    }
    case (InstructionT::kFrom): {
      ++row[inst.id];
      --row[inst.a];
      row[N] += inst.b;
      row[N + 1] += inst.c;
      break;
    }
      std::unreachable();
    }
  }
  return result;
}

void guass_jordan(Matrix &mat) {
  const auto M = mat.size();
  const auto N = mat[0].size();
  int r = 0;
  for (int c = 0; c < N - 2 && r < M; ++c) {
    for (int i = r; i < M; ++i) {
      if (!mat[i][c]) {
        continue;
      }
      std::swap(mat[i], mat[r]);
      double scalar = 1 / mat[r][c];
      for (int j = c; j < N; ++j) {
        mat[r][j] *= scalar;
      }
      for (int y = 0; y < M; ++y) {
        if (y == r) {
          continue;
        }
        scalar = -mat[y][c];
        for (int x = c; x < N; ++x) {
          mat[y][x] += scalar * mat[r][x];
        }
      }
      ++r;
      break;
    }
  }
}

int main() {
  auto [loc_map, insts] = build_instructions();
  auto mat = build_matrix(loc_map, insts);
  guass_jordan(mat);
  const auto id = loc_map["X"];
  const auto row_it = std::find_if(
      mat.begin(), mat.end(), [id](const auto &row) { return row[id] == 1; });
  if (row_it == mat.end()) {
    std::cout << "FAIL\n";
  } else {
    const auto &row = *row_it;
    const auto n = row.size();
    std::cout << row[n - 2] << ',' << row[n - 1] << '\n';
  }
}
