/* cf-test
purpose = "Sort, pop and read a list during constant evaluation."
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
  std::list<int> l{50, 22, 20};
  l.sort();
  l.pop_back();
  return l.front() + l.back();
}
static_assert(f() == 42);
int main() { return f(); }
