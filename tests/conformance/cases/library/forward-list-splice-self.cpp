/* cf-test
purpose = "Move a suffix to the front of the same forward list."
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
  std::forward_list<int> a{1, 2, 20, 22};
  auto p = std::next(a.begin(), 2);
  a.splice_after(a.before_begin(), a, std::next(a.begin()), a.end());
  return p == a.begin() ? *p + *std::next(p) : 1;
}
