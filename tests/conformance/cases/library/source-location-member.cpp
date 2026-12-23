/* cf-test
purpose = "Use the enclosing member definition for a static member default argument."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
struct X {
  static constexpr auto test(L l = L::current()) { return l.line(); }
  constexpr auto value() const {
#line 42
    return test();
  }
};
int main() { return X{}.value(); }
