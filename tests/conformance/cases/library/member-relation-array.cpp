/* cf-test
purpose = "A pointer to an entire first array is distinct from a pointer to its first element."
clauses = ["meta.member", "basic.compound"]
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
int main() {
  return (std::is_pointer_interconvertible_with_class(&A::a) &&
          std::is_corresponding_member(&A::a, &B::b))
             ? 42
             : 1;
}
