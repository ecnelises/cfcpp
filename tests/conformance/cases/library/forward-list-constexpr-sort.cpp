/* cf-test
purpose = "Sort, pop and read a forward list during constant evaluation."
clauses = ["forward.list.ops"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
constexpr int f() {
  std::forward_list<int> l{50, 20, 22};
  l.sort();
  int a = l.front();
  l.pop_front();
  return a + l.front();
}
static_assert(f() == 42);
int main() { return f(); }
