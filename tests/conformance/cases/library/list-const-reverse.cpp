/* cf-test
purpose = "Traverse a const list from crbegin to crend."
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
  const std::list<int> l{20, 22};
  auto i = l.crbegin();
  int n = *i;
  ++i;
  n += *i;
  return ++i == l.crend() ? n : 1;
}
