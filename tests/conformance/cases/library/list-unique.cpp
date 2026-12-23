/* cf-test
purpose = "Remove adjacent duplicates without removing nonadjacent equals."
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
  std::list<int> l{20, 20, 22, 22, 20};
  auto n = l.unique();
  return n == 2 && std::distance(l.begin(), l.end()) == 3
             ? l.front() + *std::next(l.begin())
             : 1;
}
