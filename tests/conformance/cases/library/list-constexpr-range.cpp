/* cf-test
purpose = "Construct a node sequence from a range during constant evaluation."
clauses = ["list.cons"]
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
  int a[] = {20, 22};
  std::list<int> l(std::from_range, a);
  return l.front() + *std::next(l.begin());
}
static_assert(f() == 42);
int main() { return f(); }
