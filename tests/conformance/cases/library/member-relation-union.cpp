/* cf-test
purpose = "No common initial sequence is defined between unions."
clauses = ["meta.member", "class.union"]
mode = "run"
result = 42
*/
#include <type_traits>

union A {
  int a;
  double y;
};
int main() {
  return (std::is_pointer_interconvertible_with_class(&A::a) &&
          std::is_pointer_interconvertible_with_class(&A::y) &&
          !std::is_corresponding_member(&A::a, &A::a))
             ? 42
             : 1;
}
