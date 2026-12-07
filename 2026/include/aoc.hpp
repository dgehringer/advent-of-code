#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <ctre.hpp>
#include <fstream>
#include <iterator>
#include <map>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace aoc {

template <ctll::fixed_string Pattern>
std::vector<std::string_view> split(std::string_view input) {
  std::vector<std::string_view> parts;

  for (auto match : ctre::split<Pattern>(input)) {
    parts.push_back(match.to_view());
  }

  return parts;
}

template <std::ranges::forward_range R>
  requires std::convertible_to<std::ranges::range_reference_t<R>,
                               std::string_view>
[[nodiscard]] constexpr std::string join(R &&range, std::string_view sep) {
  std::string out;
  std::size_t total = 0;
  bool first = true;
  for (std::string_view piece : range) {
    if (!first)
      total += sep.size();
    total += piece.size();
    first = false;
  }
  out.reserve(total);

  first = true;
  for (std::string_view piece : range) {
    if (!first)
      out += sep;
    out += piece;
    first = false;
  }
  return out;
}

template <class T = std::size_t, std::ranges::input_range R,
          class V = std::ranges::range_value_t<R>>
  requires std::is_integral_v<T>
inline std::map<V, T> count(R &&r) {
  std::map<V, T> amounts;
  for (const auto &value : r) {
    if (amounts.contains(value))
      amounts[value]++;
    else
      amounts.emplace(value, T{1});
  }
  return amounts;
}

inline std::string read_file(const std::string &path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    throw std::runtime_error("cannot open input file: " + path);
  }
  return std::string(std::istreambuf_iterator<char>(in),
                     std::istreambuf_iterator<char>());
}

inline std::vector<std::string> split_lines(std::string_view text) {
  std::vector<std::string> lines;
  if (text.empty()) {
    return lines;
  }
  if (text.back() == '\n') {
    text.remove_suffix(1);
  }
  std::size_t start = 0;
  for (;;) {
    const auto end = text.find('\n', start);
    std::string_view line = (end == std::string_view::npos)
                                ? text.substr(start)
                                : text.substr(start, end - start);
    if (!line.empty() && line.back() == '\r') {
      line.remove_suffix(1);
    }
    lines.emplace_back(line);
    if (end == std::string_view::npos) {
      break;
    }
    start = end + 1;
  }
  return lines;
}

inline std::vector<std::string> read_lines(const std::string &path) {
  return split_lines(read_file(path));
}

template <class T = std::int64_t> T to(std::string_view sv) {
  T value{};
  const auto *first = sv.data();
  const auto *last = sv.data() + sv.size();
  const auto result = std::from_chars(first, last, value);
  if (result.ec != std::errc{} || result.ptr != last) {
    throw std::runtime_error("failed to parse number: " + std::string(sv));
  }
  return value;
}

} // namespace aoc
