/* cf-test
purpose = "Preserve order when the open splice interval is empty."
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
  std::forward_list<int> a{20, 22}, b;
  a.splice_after(a.begin(), b);
  a.splice_after(a.begin(), a, a.before_begin(), a.begin());
  a.splice_after(a.begin(), b, b.before_begin(), b.end());
  return b.empty() ? a.front() + *std::next(a.begin()) : 1;
}
