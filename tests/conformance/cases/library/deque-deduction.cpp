/* cf-test
purpose = "Deduce the same element type from pointers and an initializer list."
clauses = ["deque.overview","deque.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  std::deque d(a, a + 2);
  static_assert(std::is_same_v<decltype(d), std::deque<int>>);
  std::deque e{20, 22};
  return d == e ? e[0] + d[1] : 1;
}
