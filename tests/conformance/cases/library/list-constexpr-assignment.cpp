/* cf-test
purpose = "Copy, move, clear and exchange a sequence during constant evaluation."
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
  std::list<int> a{20, 22};
  std::list<int> b;
  b = a;
  std::list<int> c(std::move(b));
  a.clear();
  a.swap(c);
  return a.front() + *std::next(a.begin());
}
static_assert(f() == 42);
int main() { return f(); }
