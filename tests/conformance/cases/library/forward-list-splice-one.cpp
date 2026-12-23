/* cf-test
purpose = "Transfer only the element following the source predecessor."
clauses = ["forward.list.ops"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.ops"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> a{20}, b{22, 9};
  auto p = b.begin();
  a.splice_after(a.begin(), b, b.before_begin());
  return p == std::next(a.begin()) && b.front() == 9 ? a.front() + *p : 1;
}
