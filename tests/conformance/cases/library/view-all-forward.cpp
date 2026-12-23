/* cf-test
purpose = "Forward references returned by both bound adaptors"
clauses = ["range.adaptor.object","func.require"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
struct Id : r::range_adaptor_closure<Id> {
  template <class R>
    requires std::ranges::range<R>
  constexpr R &operator()(R &r) const noexcept {
    return r;
  }
};
int main() {
  int a[]{40, 2};
  auto p = Id{} | Id{};
  static_assert(noexcept(p(a)));
  auto &b = p(a);
  b[0] += b[1];
  return a[0];
}
