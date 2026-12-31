/* cf-test
purpose = "Preserve access when only the final class is private."
clauses = ["class.access"]
mode = "run"
result = 42
*/
int v;
class Outer {
  struct A {
    A() = default;
    A(const A &);
  };

public:
  static void f() {
    A a;
    A b(a);
  }
};
Outer::A::A(const A &) { v = 42; }
int main() {
  Outer::f();
  return v;
}
