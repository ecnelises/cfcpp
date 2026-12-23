/* cf-test
purpose = "Distinguish copy-list deduction from single-element direct-list deduction."
clauses = ["dcl.spec.auto", "dcl.init.list"]
mode = "run"
result = 42
hosted = true
*/
#include <initializer_list>
#include <type_traits>
int main() {
  const int x = 19;
  auto a = {x, 23};
  auto b{42};
  auto &&c = {1, 2};
  static_assert(std::is_same_v<decltype(a), std::initializer_list<int>>);
  static_assert(std::is_same_v<decltype(b), int>);
  static_assert(std::is_same_v<decltype(c), std::initializer_list<int> &&>);
  int sum = 0;
  for (auto n : a)
    sum += n;
  return c.size() == 2 && b == sum ? sum : 0;
}
