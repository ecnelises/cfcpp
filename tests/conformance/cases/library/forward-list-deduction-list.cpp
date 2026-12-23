/* cf-test
purpose = "Deduce a forward list from brace-enclosed elements."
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
  std::forward_list l{20, 22};
  int n = 0;
  for (auto x : l)
    n += x;
  return n;
}
