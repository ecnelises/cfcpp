/* cf-test
purpose = "Let a constructor read the granting class's private constant."
clauses = ["class.friend", "class.ctor"]
mode = "run"
result = 42
*/
int r;
struct A {
  A();
};
class B {
  friend A::A();
  static constexpr int value = 42;
};
A::A() { r = B::value; }
int main() {
  A a;
  return r;
}
