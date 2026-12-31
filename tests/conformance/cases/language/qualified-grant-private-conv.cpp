/* cf-test
purpose = "Define a conversion in the context of the nested class."
clauses = ["class.access", "class.conv.fct"]
mode = "run"
result = 42
*/
int v;
class Outer {
  struct Holder {
    struct A {
      operator int();
    };
  };

public:
  static void f() {
    using A = Holder::A;
    v = A{};
  }
};
Outer::Holder::A::operator int() { return 42; }
int main() {
  Outer::f();
  return v;
}
