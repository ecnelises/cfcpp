/* cf-test
purpose = "Assign from an iterator pair and initializer lists."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{1, 2};
  l.assign({3, 4, 5});
  int a[] = {20, 22};
  l.assign(a, a + 2);
  auto n = l.front();
  l = {22, 30};
  return n + l.front();
}
