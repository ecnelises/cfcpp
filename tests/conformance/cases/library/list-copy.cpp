/* cf-test
purpose = "Copy construct and assign independent node sequences."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{20, 22};
  auto r = l;
  l.front() = 0;
  std::list<int> t;
  t = r;
  r.back() = 1;
  return t.front() + t.back();
}
