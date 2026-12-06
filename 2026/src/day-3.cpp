
#include <cstddef>
#include <cstdlib>
#include <flat_set>
#include <iostream>
#include <iterator>
#include <ranges>
#include <set>
#include <utility>

#include <ctre.hpp>
#include <vector>

#include "aoc.hpp"

namespace day3 {

using point_t = std::pair<int, int>;
using grid_t = std::flat_set<point_t>;

grid_t make_grid(const std::vector<std::string> &lines) {
  grid_t out;
  for (int y = 0; y < static_cast<int>(lines.size()); ++y) {
    const auto &line = lines[y];
    for (int x = 0; x < static_cast<int>(line.size()); ++x)
      if (line[x] == '#')
        out.emplace(y, x);
  }
  return out;
}

template <std::size_t Dim> int distance(const point_t &a, const point_t &b) {
  return std::abs(std::get<Dim>(b) - std::get<Dim>(a));
}

std::size_t count_squares(const grid_t &grid) {
  std::size_t squares{0};
  for (auto it = grid.begin(); it != grid.end(); ++it) {
    const auto current = *it;
    auto remaining = std::ranges::subrange(std::next(it), grid.end());
    auto in_row = remaining | std::views::take_while([current](const auto &p) {
                    return p.first == current.first;
                  });

    auto in_col = remaining | std::views::filter([current](const auto &p) {
                    return p.second == current.second;
                  });

    for (const auto &r : in_row) {
      std::size_t l = distance<1>(current, r);
      for (const auto &c : in_col) {
        if (distance<0>(current, c) == l) {
          if (grid.contains(point_t{c.first, r.second}))
            squares++;
        }
      }
    }
  }
  return squares;
}

std::size_t part1(const std::vector<std::string> &lines) {
  auto grid = make_grid(lines);
  return count_squares(grid);
}

std::array<point_t, 4> directions(const point_t &a, const point_t &b) {
  const auto dy = b.first - a.first;
  const auto dx = b.second - a.second;
  return {point_t{dy, dx}, point_t{dx, -dy}, point_t{-dy, -dx},
          point_t{-dx, dy}};
}

point_t add(const point_t &a, const point_t &b) {
  return {a.first + b.first, a.second + b.second};
}

std::size_t count_tilted_squares(const grid_t &grid) {
  std::size_t squares{0};
  std::set<std::set<point_t>> seen;
  for (auto itfirst = grid.begin(); itfirst != grid.end(); ++itfirst) {
    const auto first = *itfirst;
    for (auto itsecond = std::next(itfirst); itsecond != grid.end();
         ++itsecond) {
      const auto second = *itsecond;
      const auto [_, diff2, diff3, _] = directions(first, second);
      const auto third = add(second, diff2);
      const auto fourth = add(third, diff3);
      if (grid.contains(third) && grid.contains(fourth)) {
        auto rectangle = std::set<point_t>{{first, second, third, fourth}};
        if (!seen.contains(rectangle)) {
          squares++;
          seen.insert(rectangle);
        }
      }
    }
  }
  return squares;
}

std::size_t part2(const std::vector<std::string> &lines) {
  auto grid = make_grid(lines);
  return count_tilted_squares(grid);
}

} // namespace day3

#ifndef AOC_TESTING
int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "usage: " << argv[0] << " <input-file>\n";
    return 2;
  }
  const auto lines = aoc::read_lines(argv[1]);

  std::cout << "part 1: " << day3::part1(lines) << '\n';
  std::cout << "part 2: " << day3::part2(lines) << '\n';
  return 0;
}
#endif
