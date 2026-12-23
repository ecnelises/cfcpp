/* cf-test
purpose = "Copy, move, clear and exchange a sequence during constant evaluation."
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
  std::forward_list<int> a{20, 22};
  std::forward_list<int> b;
  b = a;
  std::forward_list<int> c(std::move(b));
  a.clear();
  a.swap(c);
  return a.front() + *std::next(a.begin());
}
static_assert(f() == 42);
int main() { return f(); }
