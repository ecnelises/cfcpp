/* cf-test
purpose = "Keep the excluded endpoint of a half-open erase range."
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
  std::list<int> l{1, 2, 3, 42};
  auto p = l.end();
  --p;
  auto r = l.erase(l.cbegin(), p);
  return r == p && l.size() == 1 ? *p : 1;
}
