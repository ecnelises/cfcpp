/* cf-test
purpose = "A qualified pointer to the first array member still denotes that array."
clauses = ["meta.member", "conv.qual"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  int a[3];
};
using M = const int (A::*)[3];
int main() {
  return (std::is_pointer_interconvertible_with_class(static_cast<M>(&A::a)))
             ? 42
             : 1;
}
