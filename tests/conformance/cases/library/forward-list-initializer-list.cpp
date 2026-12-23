/* cf-test
purpose = "Traverse elements initialized from braces."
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
  auto i = l.begin();
  int a = *i++;
  return a + *i;
}
