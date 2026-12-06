#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <flat_set>
#include <format>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
#include <numeric>
#include <optional>
#include <ranges>
#include <set>
#include <stdexcept>
#include <string_view>
#include <utility>

#include <ctre.hpp>
#include <vector>

#include "aoc.hpp"

namespace day4 {

std::size_t shortest_substring(const std::string &line) {
  using chars_t = std::set<char>;
  for (std::size_t prefix = 0; prefix < line.size(); ++prefix) {
    bool all_valid{true};
    for (std::size_t offset = 0; offset < prefix + 1; ++offset) {
      chars_t chars;
      for (auto p = offset; p < line.size(); p += (prefix + 1))
        chars.insert(line[p]);
      char c = line[offset];
      if (chars.size() > 2) {
        all_valid = false;
        break;
      } else if (chars.size() == 2 && !chars.contains('?')) {
        all_valid = false;
        break;
      }
    }
    if (all_valid) {
      return prefix + 1;
    }
  }
  return line.size();
}

std::size_t part1(const std::vector<std::string> &lines) {
  auto lengths = lines | std::views::transform(shortest_substring);
  return std::accumulate(lengths.begin(), lengths.end(), 0UL);
}

std::size_t part2(const std::vector<std::string> &lines) {
  return shortest_substring(aoc::join(lines, ""));
}

} // namespace day4

#ifndef AOC_TESTING
int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "usage: " << argv[0] << " <input-file>\n";
    return 2;
  }
  const auto lines = aoc::read_lines(argv[1]);

  std::cout << "part 1: " << day4::part1(lines) << '\n';
  std::cout << "part 2: " << day4::part2(lines) << '\n';
  return 0;
}
#endif
