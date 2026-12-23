/* cf-test
purpose = "Return the base iterator by const reference and preserve random-access category for a reference result."
clauses = ["range.transform.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {42};
  auto v = a | std::views::transform([](int &x) -> int & { return x; });
  auto it = v.begin();
  static_assert(std::is_same_v<decltype(it.base()), int *const &>);
  static_assert(std::is_same_v<typename decltype(it)::iterator_category,
                               std::random_access_iterator_tag>);
  return it.base() == a ? *it : 1;
}
