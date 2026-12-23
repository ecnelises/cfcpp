/* cf-test
purpose = "Transfer the open suffix of an rvalue source."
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
  std::forward_list<int> a{22}, b{1, 20};
  a.splice_after(a.before_begin(), std::move(b), b.begin(), b.end());
  return std::next(b.begin()) == b.end() ? a.front() + *std::next(a.begin())
                                         : 1;
}
