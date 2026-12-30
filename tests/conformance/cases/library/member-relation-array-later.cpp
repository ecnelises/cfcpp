/* cf-test
purpose = "The second member can be an array at the same address as the first."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>
struct E {};
struct A {
  [[no_unique_address]] E tag;
  int a[2];
};
int main() {
  return (!std::is_pointer_interconvertible_with_class(&A::a)) ? 42 : 1;
}
