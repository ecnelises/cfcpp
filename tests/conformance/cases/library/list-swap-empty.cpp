/* cf-test
purpose = "Link the last node to its new sentinel after exchange."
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
  std::list<int> a{42}, b;
  auto i = a.begin();
  a.swap(b);
  return a.empty() && i == b.begin() && ++i == b.end() ? b.back() : 0;
}
