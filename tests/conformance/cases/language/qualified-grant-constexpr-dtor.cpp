/* cf-test
purpose = "Check a private name in a constexpr destructor."
clauses = ["class.friend", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct A {
  constexpr ~A();
};
class B {
  friend constexpr A::~A();
  static constexpr int n = 42;
};
constexpr A::~A() { static_assert(B::n == 42); }
int main() {
  A a;
  return 42;
}
