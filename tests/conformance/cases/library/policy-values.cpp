/* cf-test
purpose = "Exercise C++26 execution policies with braced value arguments and member projections."
clauses = ["algorithms.parallel.overloads", "alg.replace"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_parallel_algorithm = 202506}
*/
#include <algorithm>
#include <execution>
struct Item {
  int v;
  bool operator==(const Item &) const = default;
};
int main() {
  auto p = std::execution::par;
  Item x[3]{};
  if (std::ranges::fill(p, x, {2}) != x + 3)
    return 1;
  if (std::ranges::fill_n(p, x, 1, {40}) != x + 1)
    return 2;
  if (std::ranges::find(p, x, {2}) != x + 1)
    return 3;
  if (std::ranges::count(p, x, x + 3, {2}, &Item::v) != 2)
    return 4;
  if (!std::ranges::contains(p, x, {40}))
    return 5;
  if (std::ranges::find_last(p, x, {2}).begin() != x + 2)
    return 6;
  if (std::ranges::search_n(p, x, 2, {2}).begin() != x + 1)
    return 7;
  std::ranges::replace(p, x, {2}, {1});
  std::ranges::replace_if(p, x, [](int v) { return v == 1; }, {2}, &Item::v);
  auto tail = std::ranges::remove(p, x + 0, x + 3, {2});
  return tail.begin() == x + 1 ? x[0].v + 2 : 8;
}
