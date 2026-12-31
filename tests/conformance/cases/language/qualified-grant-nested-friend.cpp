/* cf-test
purpose = "Preserve a nested class named as a friend type."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
struct A {
  struct Head {
    int f();
  };
};
class B {
  friend A::Head;
  static constexpr int k = 42;
};
int A::Head::f() { return B::k; }
int main() { return A::Head{}.f(); }
