/* cf-test
purpose = "Return the count and evaluate the predicate once per node."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{20, 3, 22, 11};
  int k = 0;
  auto n = l.remove_if([&](int i) {
    ++k;
    return (i % 2) != 0;
  });
  return k == 4 && n == 2 ? l.front() + *std::next(l.begin()) : 1;
}
