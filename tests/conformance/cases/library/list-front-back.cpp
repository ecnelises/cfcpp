/* cf-test
purpose = "Insert elements at opposite ends of a list."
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
  std::list<int> l;
  l.push_front(20);
  l.emplace_back(22);
  return l.front() + l.back();
}
