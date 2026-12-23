/* cf-test
purpose = "Value-initialize forward nodes and assign repeated values."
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
  std::forward_list<int> l(2);
  int n = l.front();
  l.assign(3, 14);
  for (auto i : l)
    n += i;
  return n;
}
