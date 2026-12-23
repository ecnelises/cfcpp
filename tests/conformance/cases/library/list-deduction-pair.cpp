/* cf-test
purpose = "Deduce the element type from an iterator pair."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {20, 1, 22};
  std::list l(a, a + 3);
  static_assert(std::is_same_v<decltype(l), std::list<int>>);
  return l.front() + l.back();
}
