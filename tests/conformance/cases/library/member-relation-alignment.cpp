/* cf-test
purpose = "Differing required alignment prevents a common initial sequence."
clauses = ["meta.member", "class.mem"]
mode = "run"
result = 42
*/
#include <type_traits>

struct A {
  alignas(8) int n;
};
struct B {
  int v;
};
int main() { return (!std::is_corresponding_member(&A::n, &B::v)) ? 42 : 1; }
