/* cf-test
purpose = "Preserve an iterator across splice at compile time."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
constexpr int f() {
  std::list<int> a{20}, b{22};
  auto p = b.begin();
  a.splice(a.begin(), b);
  return p == a.begin() ? *p + a.back() : 1;
}
static_assert(f() == 42);
int main() { return f(); }
