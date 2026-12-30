/* cf-test
purpose = "Distinct empty classes can share an address without sharing a declaration."
clauses = ["meta.member", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>

struct Empty {};
struct Other {};
struct A {
  [[no_unique_address]] Empty tag;
  [[no_unique_address]] Other flag;
  int k;
};
int main() {
  return (!std::is_pointer_interconvertible_with_class(&A::flag)) ? 42 : 1;
}
