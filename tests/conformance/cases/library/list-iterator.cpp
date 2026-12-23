/* cf-test
purpose = "Preserve the old list position on postincrement."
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
  auto i = l.begin();
  int a = *i++;
  return a + *i;
}
