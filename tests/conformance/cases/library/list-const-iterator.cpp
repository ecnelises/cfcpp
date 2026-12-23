/* cf-test
purpose = "Compare const and mutable iterators in either order."
clauses = ["list.overview"]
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
  auto p = l.begin();
  const auto &r = l;
  auto q = r.cbegin();
  if (p != q || q != p || p == r.cend())
    return 1;
  auto t = r.cend();
  --t;
  return *q + *t;
}
