/* cf-test
purpose = "Distinguish before_begin from end even on an empty sequence."
clauses = ["forward.list.iter"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.iter"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> l;
  const auto &r = l;
  auto x = l.before_begin();
  if (x == l.end() || x != r.cbefore_begin() || ++x != l.begin())
    return 1;
  l.push_front(42);
  return *++r.before_begin();
}
