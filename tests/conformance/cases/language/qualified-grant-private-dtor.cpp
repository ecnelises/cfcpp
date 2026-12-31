/* cf-test
purpose = "Define a nested destructor outside the private enclosing type."
clauses = ["class.access", "class.dtor"]
mode = "run"
result = 42
*/
int v;
class Outer {
  struct Holder {
    struct A {
      ~A();
    };
  };

public:
  static void f() {
    using A = Holder::A;
    A a;
  }
};
Outer::Holder::A::~A() { v = 42; }
int main() {
  Outer::f();
  return v;
}
