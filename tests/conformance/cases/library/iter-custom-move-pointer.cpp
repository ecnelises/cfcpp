/* cf-test
purpose = "Produce a nonthrowing rvalue reference on dereferencing a pointer"
clauses = ["iterator.cust.move"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
static_assert(std::same_as<std::iter_rvalue_reference_t<int *>, int &&>);
static_assert(noexcept(std::ranges::iter_move((int *)nullptr)));
int main() {
  int i = 42;
  return std::ranges::iter_move(&i);
}
