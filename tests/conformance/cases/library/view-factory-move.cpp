/* cf-test
purpose = "Own and transfer a move-only element"
clauses = ["range.single.view","range.move.wrap"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
#include <memory>
int main() {
  auto v = std::views::single(std::make_unique<int>(42));
  static_assert(r::view<decltype(v)>);
  auto w = std::move(v);
  return *w.front();
}
