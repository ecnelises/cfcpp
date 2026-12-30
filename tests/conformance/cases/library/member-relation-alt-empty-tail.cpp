/* cf-test
purpose = "The second empty object at offset zero is not the first data member."
clauses = ["meta.member", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct E {};
struct F {};
struct A {
  E e;
  [[no_unique_address]] F f;
};
int main() {
  return (!std::is_pointer_interconvertible_with_class(&A::f) &&
          std::is_pointer_interconvertible_with_class(&A::e))
             ? 42
             : 1;
}
