/* cf-test
purpose = "Only the pinned C++20 constructor can explicitly build a different base from the result of views::all."
clauses = ["range.common.overview", "range.common.view"]
mode = "run"
result = 23
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
struct Input {
  int* data;
  int* begin() { return data; }
  End end() { return End{data + 1}; }
};
struct V : std::ranges::view_base {
  V() = default;
  explicit V(std::ranges::ref_view<Input>);
  int* begin();
  End end();
};
using C = std::ranges::common_view<V>;
int main() { return std::constructible_from<C, Input&> ? 20 : 23; }
