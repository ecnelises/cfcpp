/* cf-test
purpose = "Tie an omitted aggregate member to each initialization site."
clauses = ["support.srcloc.cons","dcl.init.aggr"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
struct S {
  L loc = L::current();
  int n;
};
int main() {
  S a{.n = 1};
  S b{};
  return b.loc.line() == a.loc.line() + 1 ? 42 : 1;
}
