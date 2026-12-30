/* cf-test
purpose = "A pointer-valued member at offset zero can follow a different empty first member."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>
struct E {};
struct A {
  [[no_unique_address]] E tag;
  int *p;
};
int main() {
  return (!std::is_pointer_interconvertible_with_class(&A::p)) ? 42 : 1;
}
