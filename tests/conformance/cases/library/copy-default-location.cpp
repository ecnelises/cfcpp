/* cf-test
purpose = "Default source locations of implicit copies reflect their respective call sites."
clauses = ["support.srcloc.cons", "class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
#include <source_location>
using Site = std::source_location;
struct Item {
  unsigned line;
  Item() : line(0) {}
  Item(const Item&, Site s = Site::current()) : line(s.line()) {}
};
int main() {
  Item a;
  Item b = a;
  Item c = a;
  return b.line + 1 == c.line ? 42 : 0;
}
