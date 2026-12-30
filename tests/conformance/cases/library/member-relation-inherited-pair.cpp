/* cf-test
purpose = "A member inherited without new data can participate in the common sequence."
clauses = ["meta.member", "conv.mem"]
mode = "run"
result = 42
*/
#include <type_traits>

struct B {
  int n;
};
struct C : B {};
struct A {
  int m;
};
int C::*p = &B::n;
int main() {
  return (std::is_corresponding_member(p, &A::m) &&
          std::is_pointer_interconvertible_with_class(p))
             ? 42
             : 1;
}
