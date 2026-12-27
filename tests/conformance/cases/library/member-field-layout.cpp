/* cf-test
purpose = "Null and first member pointer values give different answers in pointer-interconvertibility and corresponding member queries."
clauses = ["meta.member", "conv.mem"]
mode = "run"
result = 42
*/
#include <type_traits>
struct S { int x, y; };
struct T { int a, b; };
using P = int S::*;
static_assert(std::is_pointer_interconvertible_with_class(&S::x));
static_assert(!std::is_pointer_interconvertible_with_class(P()));
bool check(P p, int T::*q) {
  return std::is_pointer_interconvertible_with_class(p) &&
         std::is_corresponding_member(p, q);
}
int main() {
  P p = nullptr;
  int T::*q = nullptr;
  if (std::is_corresponding_member(p, q) || check(&S::x, &T::b))
    return 1;
  return check(&S::x, &T::a) ? 42 : 2;
}
