/* cf-test
purpose = "Copy forward lists into independent nodes."
clauses = ["forward.list.cons"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.cons"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> l{20, 22};
  auto r = l;
  l.front() = 0;
  std::forward_list<int> t;
  t = r;
  r.pop_front();
  return t.front() + r.front();
}
