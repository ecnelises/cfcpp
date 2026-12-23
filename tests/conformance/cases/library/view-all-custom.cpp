/* cf-test
purpose = "Compose a standard closure and a user-defined final operation"
clauses = ["range.adaptor.object"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
struct Sum : r::range_adaptor_closure<Sum> {
  template <class R>
    requires std::ranges::range<R>
  constexpr int operator()(R &&r) const {
    return r.front() + r.back();
  }
};
int main() {
  int a[]{40, 2};
  return a | (std::views::all | Sum{});
}
