/* cf-test
purpose = "Propagate the value category of a composed adaptor"
clauses = ["range.adaptor.object"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
struct Head : r::range_adaptor_closure<Head> {
  template <class R>
    requires std::ranges::range<R>
  int operator()(R &&x) const & {
    return x.front();
  }
  template <class R>
    requires std::ranges::range<R>
  int operator()(R &&x) && {
    return x.back();
  }
};
int main() {
  int a[]{40, 2};
  auto p = std::views::all | Head{};
  return (a | p) + (a | std::move(p));
}
