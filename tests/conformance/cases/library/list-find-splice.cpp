/* cf-test
purpose = "Transfer the element selected by a generic find algorithm."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
#include <algorithm>
int main() {
  std::list<int> l{20, 22, 1};
  auto i = std::find(l.begin(), l.end(), 22);
  std::list<int> x;
  x.splice(x.end(), l, i);
  return l.front() + x.front();
}
