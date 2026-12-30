/* cf-test
purpose = "An explicit adjustment into a standard-layout derived class preserves its first inherited member."
clauses = ["meta.member", "conv.mem"]
mode = "run"
result = 42
*/
#include <type_traits>

struct Base {
  int a;
};
struct D : Base {};
int main() {
  return (std::is_pointer_interconvertible_with_class(
             static_cast<int D::*>(&Base::a)))
             ? 42
             : 1;
}
