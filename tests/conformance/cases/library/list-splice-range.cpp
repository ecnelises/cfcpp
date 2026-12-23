/* cf-test
purpose = "Move a half-open range and update both sizes."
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
  std::list<int> a{3}, b{1, 20, 22, 2};
  auto p = std::next(b.begin());
  auto q = std::prev(b.end());
  a.splice(a.end(), b, p, q);
  return a.size() == 3 && b.size() == 2 && p == std::next(a.begin())
             ? *p + a.back()
             : 1;
}
