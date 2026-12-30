/* cf-test
purpose = "A base subobject at offset zero does not preclude the first declared member."
clauses = ["meta.member", "basic.compound"]
mode = "run"
result = 42
*/
#include <type_traits>

struct Empty {};
struct D : Empty {
  int x;
  int y;
};
int main() {
  return (std::is_pointer_interconvertible_with_class(&D::x) &&
          !std::is_pointer_interconvertible_with_class(&D::y))
             ? 42
             : 1;
}
