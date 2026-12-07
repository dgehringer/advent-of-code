#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <ctre.hpp>
#include <format>
#include <map>
#include <ranges>
#include <set>
#include <stdexcept>
#include <string_view>

#include <ctre.hpp>
#include <vector>

#include "aoc.hpp"

namespace day6 {

using graph_t = std::map<int, std::set<int>>;
using distances_t = std::map<int, std::size_t>;

graph_t read_input(const std::vector<std::string> &lines) {
  graph_t out;
  for (const auto &input : lines) {
    auto id_and_connections = aoc::split<"-">(input);
    auto id = aoc::to<int>(id_and_connections.front());
    out.emplace(id, std::set<int>{});
    for (auto link : aoc::split<",">(id_and_connections.back()) |
                         std::views::transform(aoc::to<int>)) {
      if (out.contains(link))
        out[link].insert(id);
      else
        out.emplace(link, std::set<int>{id});
      out[id].insert(link);
    }
  }
  return out;
}

distances_t find_node(const graph_t &graph, int node) {
  std::set<int> remaining{node};
  distances_t dists;
  for (auto step = 1; step < graph.size(); ++step) {
    std::set<int> sweep;
    for (auto n : remaining)
      for (auto nn : graph.at(n)) {
        if (!dists.contains(nn))
          dists.emplace(nn, step);
        if (dists[nn] == step)
          sweep.insert(nn);
      }
    remaining = std::move(sweep);
  }
  return dists;
}

std::vector<distances_t> distances_to_corners(const graph_t &graph) {
  return graph | std::views::filter([](const auto &pair) {
           return pair.second.size() == 2;
         }) |
         std::views::transform([&graph](const auto &pair) {
           return find_node(graph, pair.first);
         }) |
         std::ranges::to<std::vector<distances_t>>();
}

std::size_t part1(const std::vector<std::string> &lines) {
  auto graph = read_input(lines);
  auto distances = distances_to_corners(graph);
  for (const auto &node : std::views::elements<0>(graph)) {
    // the middle points has the same distance to each corner
    auto dists_to_corners =
        distances | std::views::transform([node](auto &d) { return d[node]; }) |
        std::ranges::to<std::set<std::size_t>>();

    if (dists_to_corners.size() == 1)
      return node;
  }
  throw std::runtime_error{"No middle point found"};
}

std::array<int, 2> part2(const std::vector<std::string> &lines) {
  auto graph = read_input(lines);
  std::vector<int> distances;
  for (auto &d : distances_to_corners(graph))
    distances.push_back(static_cast<int>(d[2026]));
  std::ranges::sort(distances);

  auto s = static_cast<int>(std::sqrt(graph.size())) - 1;

  std::cout << std::format("{}\n", distances);

  return {(distances[2] - distances[0] + s) / 2,
          (distances[0] + distances[2] + s) / 2};
}

} // namespace day6

#ifndef AOC_TESTING
int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "usage: " << argv[0] << " <input-file>\n";
    return 2;
  }
  const auto lines = aoc::read_lines(argv[1]);

  std::cout << "part 1: " << day6::part1(lines) << '\n';
  std::cout << "part 2: " << std::format("{}", day6::part2(lines)) << '\n';
  return 0;
}
#endif
