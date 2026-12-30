/* cf-test
purpose = "An empty subobject after a scalar does not acquire the scalar's status by overlapping it."
clauses = ["meta.member", "basic.compound", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct E {};
struct A {
  int n;
  [[no_unique_address]] E e;
};
int main() {
  return (std::is_pointer_interconvertible_with_class(&A::n) &&
          !std::is_pointer_interconvertible_with_class(&A::e))
             ? 42
             : 1;
}
