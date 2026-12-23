/* cf-test
purpose = "Copy a value into a fixed number of forward nodes."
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
  std::forward_list<int> l(3, 14);
  int n = 0;
  for (auto x : l)
    n += x;
  return n;
}
