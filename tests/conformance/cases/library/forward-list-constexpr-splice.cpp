/* cf-test
purpose = "Preserve a forward iterator across splice during constant evaluation."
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
  std::forward_list<int> a{20}, b{22};
  auto p = b.begin();
  a.splice_after(a.before_begin(), b);
  return p == a.begin() ? *p + *std::next(p) : 1;
}
static_assert(f() == 42);
int main() { return f(); }
