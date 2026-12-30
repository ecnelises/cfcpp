/* cf-test
purpose = "A call returning a member pointer is evaluated once on a successful query."
clauses = ["meta.member", "expr.call"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  int x;
  int y;
};
struct B {
  int a;
  int b;
};
int k = 0;
int A::*pick() {
  ++k;
  return &A::y;
}
int main() {
  return (std::is_corresponding_member(pick(), &B::b) && k == 1) ? 42 : 1;
}
