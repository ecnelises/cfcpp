/* cf-test
purpose = "Rebind the location in a member initializer subexpression."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
struct A {
  unsigned v = L::current().line();
  constexpr A(int) {}
  constexpr A(double) {}
};
int main() {
  static_assert(A(2.0).v - A(1).v == 1);
  return 42;
}
