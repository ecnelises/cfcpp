/* cf-test
purpose = "A cv-qualified data member and an unqualified one can be corresponding members."
clauses = ["meta.member", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>

struct A {
  int a;
};
struct B {
  const int b;
};
int main() {
  return (std::is_pointer_interconvertible_with_class(
              static_cast<const int A::*>(&A::a)) &&
          std::is_corresponding_member(&A::a, &B::b))
             ? 42
             : 1;
}
