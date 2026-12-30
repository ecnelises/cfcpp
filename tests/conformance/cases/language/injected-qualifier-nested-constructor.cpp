/* cf-test
purpose = "Define the constructor of a privately nested class outside its owner."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct B {
    int n;
    B();
  };

public:
  static int f() {
    B b;
    return b.n;
  }
};
A::B::B() : n(42) {}
int main() { return A::f(); }
