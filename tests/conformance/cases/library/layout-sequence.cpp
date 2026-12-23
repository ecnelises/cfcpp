/* cf-test
purpose = "Member correspondence requires the same position inside the common initial sequence."
clauses = ["meta.member","class.mem"]
mode = "constexpr"
*/
#include <type_traits>
struct A {
  int x;
  int y;
  char c;
};
struct B {
  int a;
  int b;
  short s;
};
static_assert(std::is_corresponding_member(&A::y, &B::b) &&
              !std::is_corresponding_member(&A::x, &B::b) &&
              !std::is_corresponding_member(&A::c, &B::s));
