/* cf-test
purpose = "A base member adjusted to the derived class still follows its empty predecessor."
clauses = ["meta.member", "conv.mem"]
mode = "run"
result = 42
*/
#include <type_traits>

struct Empty {};
struct B {
  [[no_unique_address]] Empty tag;
  int n;
};
struct D : B {};
int main() {
  return (!std::is_pointer_interconvertible_with_class(
             static_cast<int D::*>(&B::n)))
             ? 42
             : 1;
}
