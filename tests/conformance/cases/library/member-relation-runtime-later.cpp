/* cf-test
purpose = "A runtime selection of the second member is rejected even when its offset is zero."
clauses = ["meta.member", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>

struct Empty {};
struct A {
  [[no_unique_address]] Empty tag;
  char value;
};
bool f(char A::*p) { return std::is_pointer_interconvertible_with_class(p); }
int main() { return (!f(&A::value)) ? 42 : 1; }
