#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

enum class InstructionT {
  kBetween,
  kFrom,
};

struct Instruction {
  InstructionT inst;
  int a;
  int b;
  int c;
};

std::optional<std::pair<int, int>>
dfs(int id, std::unordered_map<int, std::pair<int, int>> &id_pos_mp,
    std::unordered_map<int, std::vector<Instruction>> &id_inst_mp) {
  if (id_pos_mp.contains(id)) {
    return id_pos_mp[id];
  }
  for (const auto &inst : id_inst_mp[id]) {
    if (inst.inst == InstructionT::kBetween) {
      auto a = dfs(inst.a, id_pos_mp, id_inst_mp);
      if (!a) {
        continue;
      }
      auto b = dfs(inst.b, id_pos_mp, id_inst_mp);
      if (!b) {
        continue;
      }
      auto pos = std::make_pair((a->first + b->first) / 2,
                                (a->second + b->second) / 2);
      id_pos_mp[id] = pos;
      return pos;
    } else {
      auto a = dfs(inst.a, id_pos_mp, id_inst_mp);
      if (!a) {
        continue;
      }
      auto pos = std::make_pair(a->first + inst.b, a->second + inst.c);
      id_pos_mp[id] = pos;
      return pos;
    }
  }
  return std::nullopt;
}

int main() {
  std::string input;
  std::unordered_map<std::string, int> loc_id_mp;
  std::unordered_map<int, std::vector<Instruction>> id_inst_mp;
  std::unordered_map<int, std::pair<int, int>> id_pos_mp;
  while (std::getline(std::cin, input)) {
    constexpr std::string_view kIs{" is "};
    auto idx = input.find(kIs);
    std::string loc{input.substr(0, idx)};
    input = input.substr(idx + kIs.size());
    if (!loc_id_mp.contains(loc)) {
      loc_id_mp[loc] = loc_id_mp.size();
    }
    int id = loc_id_mp[loc];
    if (id_pos_mp.contains(id)) {
      continue;
    }
    if (input[0] == 'a') {
      constexpr std::string_view kAt{"at "};
      input = input.substr(kAt.size());
      auto comma_idx = input.find(',');
      id_pos_mp[id] = {std::stoi(input.substr(0, comma_idx)),
                       std::stoi(input.substr(comma_idx + 1))};
    } else if (input[0] == 'b') {
      constexpr std::string_view kBetween{"between "};
      constexpr std::string_view kAnd{" and "};
      input = input.substr(kBetween.size());
      auto and_idx = input.find(kAnd);
      std::string first{input.substr(0, and_idx)};
      std::string second{input.substr(and_idx + kAnd.size())};
      if (!loc_id_mp.contains(first)) {
        loc_id_mp[first] = loc_id_mp.size();
      }
      if (!loc_id_mp.contains(second)) {
        loc_id_mp[second] = loc_id_mp.size();
      }
      id_inst_mp[id].push_back(
          {InstructionT::kBetween, loc_id_mp[first], loc_id_mp[second]});
    } else {
      constexpr std::string_view kFrom{" from "};
      auto comma_idx = input.find(',');
      int first = std::stoi(input.substr(0, comma_idx));
      input = input.substr(comma_idx + 1);
      auto from_idx = input.find(kFrom);
      int second = std::stoi(input.substr(0, from_idx));
      std::string other{input.substr(from_idx + kFrom.size())};
      if (!loc_id_mp.contains(other)) {
        loc_id_mp[other] = loc_id_mp.size();
      }
      int other_id = loc_id_mp[other];
      id_inst_mp[id].push_back({InstructionT::kFrom, other_id, first, second});
    }
  }
  int root = loc_id_mp["SHOVEL"];
  auto res = dfs(root, id_pos_mp, id_inst_mp);
  if (!res) {
    std::cout << "FAIL\n";
  } else {
    std::cout << res->first << ',' << res->second << '\n';
  }
}
