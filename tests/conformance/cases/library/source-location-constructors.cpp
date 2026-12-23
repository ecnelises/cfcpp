/* cf-test
purpose = "Distinguish definitions of the constructors that use one default member initializer."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
struct S {
  L loc = L::current();
  S(int) {}
  S(double) {}
};
int main() {
  S a(1);
  S b(2.0);
  return a.loc.line() + 1 == b.loc.line() ? 42 : 1;
}
