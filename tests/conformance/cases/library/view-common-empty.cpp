/* cf-test
purpose = "An empty range with a distinct sentinel compares equal through both const and mutable access."
clauses = ["range.common.overview", "range.common.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
using V = std::ranges::subrange<int*, End>;
int main() {
  int n = 0;
  auto range = V(&n, End{&n}) | std::views::common;
  const auto& other = range;
  return range.empty() && other.begin() == range.end() &&
         std::ranges::distance(other) == 0 ? 42 : 1;
}
