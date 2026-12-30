/* cf-test
purpose = "A class layout that precludes a match still evaluates its function argument."
clauses = ["meta.member", "expr.call"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  int x;
  virtual void f() {};
};
int k = 0;
int A::*pick() {
  ++k;
  return &A::x;
}
int main() {
  return (!std::is_pointer_interconvertible_with_class(pick()) && k == 1) ? 42
                                                                          : 1;
}
