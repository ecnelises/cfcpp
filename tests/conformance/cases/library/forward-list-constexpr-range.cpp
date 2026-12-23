/* cf-test
purpose = "Construct a node sequence from a range during constant evaluation."
clauses = ["forward.list.cons"]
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
  int a[] = {20, 22};
  std::forward_list<int> l(std::from_range, a);
  return l.front() + *std::next(l.begin());
}
static_assert(f() == 42);
int main() { return f(); }
