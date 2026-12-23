/* cf-test
purpose = "Traverse a sorted forward list."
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
  std::forward_list<int> l{90, 20, 22};
  l.sort();
  auto i = l.begin();
  int a = *i++;
  return a + *i;
}
