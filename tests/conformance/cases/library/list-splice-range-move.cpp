/* cf-test
purpose = "Transfer a suffix from an rvalue source list."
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
  std::list<int> a{22}, b{1, 20};
  a.splice(a.begin(), std::move(b), std::next(b.begin()), b.end());
  return a.size() == 2 && b.size() == 1 ? a.front() + a.back() : 1;
}
