/* cf-test
purpose = "Order unequal and proper-prefix forward sequences."
clauses = ["forward.list.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> a{1, 2}, b{2, 3}, c{1, 2, 4};
  return a < b && a < c && b != c && a == a && (b <=> c) > 0 ? 42 : 0;
}
