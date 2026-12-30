/* cf-test
purpose = "Runtime and constant evaluation select corresponding members at the same position."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  int x;
  int y;
};
struct B {
  int a;
  int b;
};
constexpr bool match(int A::*a, int B::*b) {
  return std::is_corresponding_member(a, b);
}
static_assert(match(&A::x, &B::a));
static_assert(!match(&A::x, &B::b));
int main() { return (match(&A::y, &B::b) && !match(nullptr, &B::a)) ? 42 : 1; }
