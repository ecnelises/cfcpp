/* cf-test
purpose = "Array members with identical bounds participate in a common initial sequence."
clauses = ["meta.member", "class.mem"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  int a[2];
};
struct B {
  int b[2];
};
int main() { return std::is_corresponding_member(&A::a, &B::b) ? 42 : 1; }
