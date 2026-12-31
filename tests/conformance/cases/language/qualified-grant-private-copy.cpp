/* cf-test
purpose = "Define the copy constructor of a doubly nested class."
clauses = ["class.access", "class.copy.ctor"]
mode = "run"
result = 42
*/
int v;
class Outer {
  struct Holder {
    struct A {
      A() = default;
      A(const A &);
    };
  };

public:
  static void f() {
    using A = Holder::A;
    A a;
    A b(a);
  }
};
Outer::Holder::A::A(const A &) { v = 42; }
int main() {
  Outer::f();
  return v;
}
