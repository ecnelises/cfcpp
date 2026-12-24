/* cf-test
purpose = "Destroy and replace a union with an explicitly destroyed member during constant evaluation"
clauses = ["class.union", "basic.life", "expr.const"]
mode = "run"
result = 42
*/
#include <memory>
struct X {
  int a;
  constexpr ~X() {}
};
union U {
  X x;
  constexpr ~U() {}
};
constexpr int test() {
  U u{X{42}};
  u.x.~X();
  u.~U();
  std::construct_at(&u, U{X{42}});
  return u.x.a;
}
static_assert(test() == 42);
int main() { return test(); }
