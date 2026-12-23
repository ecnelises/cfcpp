/* cf-test
purpose = "Return a contiguous underlying address including the past-the-end position"
clauses = ["counted.iter.elem","counted.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
struct A {
  int x;
};
using C = std::counted_iterator<A *>;
static_assert(std::contiguous_iterator<C>);
static_assert(std::same_as<typename std::iterator_traits<C>::pointer, A *>);
int main() {
  A a[] = {{42}};
  C c(a, 1);
  return std::to_address(c) == a && std::to_address(c + 1) == a + 1 ? c->x : 0;
}
