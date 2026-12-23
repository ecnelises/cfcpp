/* cf-test
purpose = "Combine sort, merge, removal, unique and reverse during constant evaluation."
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
  std::forward_list<int> a{22, 22, 20, 20}, b{2, 19};
  a.sort();
  a.unique();
  a.merge(b);
  a.remove_if([](int x) { return x < 20; });
  a.reverse();
  return a.front() + *std::next(a.begin());
}
static_assert(f() == 42);
int main() { return f(); }
