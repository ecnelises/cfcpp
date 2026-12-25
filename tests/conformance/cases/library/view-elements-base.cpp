/* cf-test
purpose = "Change from a copied base iterator to a const reference in C++23."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
P a[1];
auto i = std::views::keys(a).begin();
static_assert(std::same_as<decltype(std::move(i).base()), P*>);
int main() {
  if constexpr (std::same_as<decltype(i.base()), P*>) return 20;
  if constexpr (std::same_as<decltype(i.base()), P* const&> && noexcept(i.base())) return 42;
  return 0;
}
