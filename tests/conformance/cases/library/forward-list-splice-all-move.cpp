/* cf-test
purpose = "Empty the source after splicing an rvalue forward list."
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
  std::forward_list<int> a{9}, b{20, 22};
  auto i = b.begin();
  a.splice_after(a.before_begin(), std::move(b));
  return i == a.begin() && b.empty() ? *i + *std::next(i) : 1;
}
