/* cf-test
purpose = "Remove the last node after a default sort."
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
  std::list<int> l{90, 22, 20};
  l.sort();
  l.pop_back();
  return l.front() + l.back();
}
