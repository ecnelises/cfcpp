/* cf-test
purpose = "Order unequal and proper-prefix sequences lexicographically."
clauses = ["list.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> a{1, 2}, b{1, 3}, c{1, 2, 3};
  return a < b && a < c && b != c && a == a && (b <=> a) > 0 ? 42 : 0;
}
