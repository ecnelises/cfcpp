/* cf-test
purpose = "Define a constructor inside a private nested class hierarchy."
clauses = ["class.access", "class.ctor"]
mode = "run"
result = 42
*/
int v;
class Outer {
  struct Holder {
    struct A {
      A(int);
    };
  };

public:
  static void f() {
    using A = Holder::A;
    A a(42);
  }
};
Outer::Holder::A::A(int i) { v = i; }
int main() {
  Outer::f();
  return v;
}
