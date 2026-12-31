/* cf-test
purpose = "Default a constructor reached through a private enclosing class."
clauses = ["class.access", "dcl.fct.def.default"]
mode = "run"
result = 42
*/
int v;
class Outer {
  struct Holder {
    struct A {
      A();
    };
  };

public:
  static void f() {
    using A = Holder::A;
    A a;
    v = 42;
  }
};
Outer::Holder::A::A() = default;
int main() {
  Outer::f();
  return v;
}
