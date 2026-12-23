/* cf-test
purpose = "Return the first element inserted from an iterator pair."
clauses = ["list.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{2};
  int a[] = {20, 22};
  auto p = l.insert(l.end(), a, a + 2);
  return *p + l.back();
}
