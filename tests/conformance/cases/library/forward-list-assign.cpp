/* cf-test
purpose = "Assign a forward list from a pair and initializer lists."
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
  std::forward_list<int> l{2};
  l.assign({4, 5});
  int a[] = {20, 3};
  l.assign(a, a + 2);
  int n = l.front();
  l = {22, 1};
  return n + l.front();
}
