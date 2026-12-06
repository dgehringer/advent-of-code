#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string_view>

#include "aoc.hpp"

namespace day2 {

static constexpr std::array<char, 6> colors{'r', 'o', 'y', 'g', 'b', 'v'};

std::size_t distance(char from, char to, std::size_t offset = 0UL) {
  if (from == to)
    return colors.size();
  else {
    std::size_t dist{0};
    while (colors.at((offset + dist) % colors.size()) != to)
      dist++;
    return dist;
  }
}

std::size_t compute_distance(std::string_view commands) {
  std::size_t ptr{0};
  char current = 'r';
  for (char to : commands) {
    ptr += distance(current, to, ptr);
    current = to;
  }

  return ptr;
};

std::size_t part1(std::string_view line) { return compute_distance(line); }

std::size_t part2(std::string_view line) {
  std::string rearranged(line);
  std::map<char, int> indices = {{'r', 6}, {'v', 5}, {'b', 4},
                                 {'g', 3}, {'y', 2}, {'o', 1}};
  std::ranges::sort(rearranged, std::greater{},
                    [&indices](const char c) { return indices.at(c); });

  return compute_distance(rearranged);
}

} // namespace day2

#ifndef AOC_TESTING
int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "usage: " << argv[0] << " <input-file>\n";
    return 2;
  }
  const auto lines = aoc::read_lines(argv[1]);
  if (lines.size() != 1)
    throw std::invalid_argument{"Must have size one"};
  std::string_view line = std::string_view{lines[0]};
  std::cout << "part 1: " << day2::part1(line) << '\n';
  std::cout << "part 2: " << day2::part2(line) << '\n';
  return 0;
}
#endif
