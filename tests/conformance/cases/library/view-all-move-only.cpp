/* cf-test
purpose = "Allow a move-only adaptor in a temporary composition"
clauses = ["range.adaptor.object"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
struct First : r::range_adaptor_closure<First> {
  First() = default;
  First(First &&) = default;
  First(const First &) = delete;
  template <class R>
    requires std::ranges::range<R>
  int operator()(R &&x) && {
    return x.front();
  }
};
int main() {
  int a[]{42};
  auto p = std::views::all | First{};
  static_assert(!std::copy_constructible<decltype(p)>);
  return a | std::move(p);
}
