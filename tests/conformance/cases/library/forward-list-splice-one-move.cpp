/* cf-test
purpose = "Transfer from an rvalue source using its predecessor iterator."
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
  std::forward_list<int> a{22}, b{2, 20};
  auto p = std::next(b.begin());
  a.splice_after(a.before_begin(), std::move(b), b.begin());
  return a.begin() == p && std::next(b.begin()) == b.end()
             ? a.front() + *std::next(p)
             : 1;
}
