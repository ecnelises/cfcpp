/* cf-test
purpose = "Splice all nodes after the predecessor of the first element."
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
  std::forward_list<int> l{22}, r{20};
  l.splice_after(l.before_begin(), r);
  int n = 0;
  for (auto x : l)
    n += x;
  return r.empty() ? n : 1;
}
