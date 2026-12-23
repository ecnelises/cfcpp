/* cf-test
purpose = "Merge a descending rvalue source under a custom ordering."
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
  std::list<int> a{22, 3}, b{20};
  a.merge(std::move(b), [](int x, int y) { return x > y; });
  return b.empty() ? a.front() + *std::next(a.begin()) : 1;
}
