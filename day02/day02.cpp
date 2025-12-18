#include <algorithm>
#include <iostream>
#include <print>
#include <ranges>
#include <string>
#include <vector>

bool invalid_id(long long id) {
  auto id_str = std::to_string(id);
  auto first_half = id_str | std::views::take(std::ranges::size(id_str) / 2);
  auto second_half = id_str | std::views::drop(std::ranges::size(id_str) / 2);

  return std::ranges::equal(first_half, second_half);
}

auto count_invalid_ids(auto&& id_range) {
  return std::ranges::fold_left(id_range | std::views::filter(invalid_id), 0,
                                [](auto acc, auto&& id) { return acc + (invalid_id(id) ? id : 0); });
}

bool invalid_id_stricter(long long id) {
  auto id_str = std::to_string(id);

  for (size_t pattern_len = 1; pattern_len <= id_str.size() / 2; ++pattern_len) {
    if (id_str.size() % pattern_len != 0) {
      continue;
    }

    auto chunks = id_str | std::views::chunk(pattern_len);
    auto pattern = *std::ranges::begin(chunks);
    auto repeating_pattern = std::ranges::all_of(chunks, [&pattern](auto&& chunk) { return std::ranges::equal(chunk, pattern); });
    if (repeating_pattern) {
      return true;
    }
  }

  return false;
}

auto count_invalid_ids_stricter(auto&& id_range) {
  return std::ranges::fold_left(id_range | std::views::filter(invalid_id_stricter), 0,
                                [](auto acc, auto&& id) { return acc + (invalid_id_stricter(id) ? id : 0); });
}

auto to_numbers_range(std::string_view id_range_str) {
  auto split_result = id_range_str | std::views::split('-');
  std::vector<long long> limits;

  for (auto&& part : split_result) {
    std::string number_str(part.begin(), part.end());
    limits.push_back(std::stoll(number_str));
  }

  return std::views::iota(limits[0], limits[1] + 1) | std::ranges::to<std::vector>();
}

int main() {
  std::string line;
  std::getline(std::cin, line);
  if (line.empty()) {
    return 0;
  }

  auto id_ranges = line | std::views::split(',') | std::views::transform([](auto&& range_str) {
                     return to_numbers_range(std::string_view(range_str.begin(), range_str.end()));
                   });

  auto invalid_ids =
      std::ranges::fold_left(id_ranges | std::views::transform([](auto&& r) { return count_invalid_ids(r); }), 0, std::plus{});

  auto invalid_ids_stricter =
      std::ranges::fold_left(id_ranges | std::views::transform([](auto&& r) { return count_invalid_ids_stricter(r); }), 0, std::plus{});

  std::println("invalid ids: {}", invalid_ids);
  std::println("invalid ids stricter: {}", invalid_ids_stricter);
}
