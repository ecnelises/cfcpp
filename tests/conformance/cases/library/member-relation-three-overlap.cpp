/* cf-test
purpose = "A scalar and a second empty tag overlap a first empty member."
clauses = ["meta.member", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct E {};
struct F {};
struct A {
  [[no_unique_address]] E first;
  [[no_unique_address]] F tag;
  int n;
};
bool test(F A::*p) { return std::is_pointer_interconvertible_with_class(p); }
int main() {
  return (!test(&A::tag) &&
          !std::is_pointer_interconvertible_with_class(&A::n) &&
          std::is_pointer_interconvertible_with_class(&A::first))
             ? 42
             : 1;
}
