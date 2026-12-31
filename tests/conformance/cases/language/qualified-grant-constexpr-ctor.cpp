/* cf-test
purpose = "Allow a constexpr constructor to access a private member."
clauses = ["class.friend", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct A {
  int value;
  constexpr A();
};
class B {
  friend constexpr A::A();
  static constexpr int n = 42;
};
constexpr A::A() : value(B::n) {}
int main() { return A{}.value; }
