/* cf-test
purpose = "Preserve a friend function returning a nested class."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
struct A {
  struct Head {
    int x;
  };
};
class B {
  friend A::Head f();
  static constexpr int k = 42;
};
A::Head f() { return {B::k}; }
int main() { return f().x; }
