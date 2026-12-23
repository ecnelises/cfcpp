/* cf-test
purpose = "Find nonmember iterators through hidden friends using only argument-dependent lookup"
clauses = ["range.access.begin","range.access.end"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace adl {
struct R {
  int x;
  friend int *begin(R &r) noexcept { return &r.x; }
  friend int *end(R &r) noexcept { return &r.x + 1; }
};
} // namespace adl
int main() {
  adl::R r{42};
  static_assert(noexcept(std::ranges::end(r)));
  return std::ranges::end(r) - std::ranges::begin(r) == 1
             ? *std::ranges::begin(r)
             : 0;
}
