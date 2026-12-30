/* cf-test
purpose = "Differently aligned fields sharing an empty tag's offset do not correspond."
clauses = ["meta.member", "class.mem", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>

struct Empty {};
struct A {
  [[no_unique_address]] Empty tag;
  int n;
};
struct B {
  [[no_unique_address]] Empty tag;
  alignas(8) int v;
};
int main() { return (!std::is_corresponding_member(&A::n, &B::v)) ? 42 : 1; }
