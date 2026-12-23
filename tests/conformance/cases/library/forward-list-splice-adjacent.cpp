/* cf-test
purpose = "Do nothing when inserting before or after the same node."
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
  std::forward_list<int> a{20, 22};
  auto p = a.begin();
  a.splice_after(p, a, p);
  a.splice_after(std::next(p), a, p);
  return a.front() == 20 ? *p + *std::next(p) : 1;
}
