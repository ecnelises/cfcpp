/* cf-test
purpose = "Exclude both endpoints of a forward splice interval."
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
  std::forward_list<int> a{3}, b{1, 20, 22, 2};
  auto p = std::next(b.begin());
  auto q = std::next(b.begin(), 3);
  a.splice_after(a.begin(), b, b.begin(), q);
  return p == std::next(a.begin()) && q == std::next(b.begin())
             ? *p + *std::next(p)
             : 1;
}
