#include <algorithm>
#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>


#include "aoc.hpp"

namespace day1 {

template <class Comp>
std::int64_t summarize(const std::vector<std::string> &lines) {
  using pair_t = std::pair<std::int64_t, std::int64_t>;
  auto counts = aoc::count<std::int64_t>(
      lines | std::ranges::views::transform(aoc::to<std::int64_t>));
  std::vector<pair_t> occurrences(counts.begin(), counts.end());
  std::ranges::sort(occurrences, Comp{}, &pair_t::second);
  std::int64_t result{1};
  for (auto index = 0; index < 3; ++index)
    result *= occurrences[index].first;

  return result;
}

std::int64_t part1(const std::vector<std::string> &lines) {
  return summarize<std::greater<std::int64_t>>(lines);
}
std::int64_t part2(const std::vector<std::string> &lines) {
  return summarize<std::less<std::int64_t>>(lines);
}

} // namespace day1

#ifndef AOC_TESTING
int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "usage: " << argv[0] << " <input-file>\n";
    return 2;
  }
  const auto lines = aoc::read_lines(argv[1]);
  std::cout << "part 1: " << day1::part1(lines) << '\n';
  std::cout << "part 2: " << day1::part2(lines) << '\n';
  return 0;
}
#endif
