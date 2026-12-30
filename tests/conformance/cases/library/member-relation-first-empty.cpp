/* cf-test
purpose = "At a shared address only the first declared empty tag is pointer-interconvertible with its class."
clauses = ["meta.member", "basic.compound", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>

struct Empty {};
struct A {
  [[no_unique_address]] Empty tag;
  int value;
};
int main() {
  return (std::is_pointer_interconvertible_with_class(&A::tag) &&
          !std::is_pointer_interconvertible_with_class(&A::value))
             ? 42
             : 1;
}
