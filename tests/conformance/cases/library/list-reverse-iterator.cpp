/* cf-test
purpose = "Traverse a list from the back."
clauses = ["list.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{20, 22};
  auto i = l.rbegin();
  int a = *i++;
  return a + *i;
}
