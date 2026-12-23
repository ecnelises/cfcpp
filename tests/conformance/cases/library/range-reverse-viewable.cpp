/* cf-test
purpose = "Classify view_base derivation and exclude temporary initializer lists"
clauses = ["range.view","range.refinements"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <vector>
struct R : std::ranges::view_base {
  int *begin();
  int *end();
};
static_assert(std::ranges::view<R>);
static_assert(!std::ranges::view<std::vector<int>>);
static_assert(std::ranges::viewable_range<R>);
static_assert(!std::ranges::viewable_range<std::initializer_list<int>>);
static_assert(std::ranges::viewable_range<std::vector<int> &>);
int main() { return 42; }
