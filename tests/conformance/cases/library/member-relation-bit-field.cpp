/* cf-test
purpose = "Storage allocated to an unnamed bit-field precedes the data member."
clauses = ["meta.member", "class.bit"]
mode = "run"
result = 42
*/
#include <type_traits>

struct A {
  int : 1;
  int value;
};
int main() {
  return (!std::is_pointer_interconvertible_with_class(&A::value)) ? 42 : 1;
}
