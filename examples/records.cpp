#include <algorithm>
#include <compare>
#include <print>
#include <string_view>
#include <vector>

using namespace std::string_view_literals;

struct Record {
  int priority;
  std::string_view label;
  constexpr auto operator<=>(const Record &) const = default;
};

int main() {
  std::vector<Record> rows{{3, "olive"sv}, {1, "lime"sv}, {3, "apple"sv}};
  std::sort(rows.begin(), rows.end());
  for (auto &row : rows)
    std::println("{} {}", row.priority, row.label);
}
