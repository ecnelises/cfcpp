/* cf-test
purpose = "Erase matching elements during constant evaluation."
clauses = ["list.erasure"]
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
  std::list<int> l{20, 1, 22, 1};
  std::erase(l, 1);
  return l.front() + *std::next(l.begin());
}
static_assert(f() == 42);
int main() { return f(); }
