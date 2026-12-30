/* cf-test
purpose = "A qualification conversion of the member pointer leaves the declared pointer member unchanged."
clauses = ["meta.member", "conv.qual"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  int *x;
};
struct B {
  int *y;
};
int main() {
  const int *const A::*p = &A::x;
  return std::is_corresponding_member(p, &B::y) ? 42 : 1;
}
