/* cf-test
purpose = "The first field of enumeration type retains its identity."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>
enum class E { v };
struct A {
  E field;
};
int main() {
  return (std::is_pointer_interconvertible_with_class(&A::field)) ? 42 : 1;
}
