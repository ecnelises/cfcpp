/* cf-test
purpose = "Invoke a data member pointer and preserve the lvalue result."
clauses = ["range.transform.iterator","func.invoke"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
struct Pair {
  int k;
};
int main() {
  Pair a[] = {{13}, {22}};
  auto v = a | std::views::transform(&Pair::k);
  static_assert(
      std::is_same_v<std::ranges::range_reference_t<decltype(v)>, int &>);
  v[0] = 20;
  return a[0].k + v[1];
}
