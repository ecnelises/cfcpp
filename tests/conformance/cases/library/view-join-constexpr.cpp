/* cf-test
purpose = "A join iterator can skip and decrement in constant evaluation."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "constexpr"
*/
#include <ranges>
constexpr int flatten() {
  int a[][1]{{20}, {22}};
  auto v = std::views::join(a);
  auto i = v.end();
  int x = *--i;
  return x + *--i;
}
static_assert(flatten() == 42);
