/* cf-test
purpose = "Report the caller of a constructor with a default argument."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
struct S {
  L loc;
  constexpr S(L l = L::current()) : loc(l) {}
};
int main() {
  S a;
  S b;
  return a.loc.line() + 1 == b.loc.line() ? 42 : 1;
}
