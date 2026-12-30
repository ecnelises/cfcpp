/* cf-test
purpose = "Define the destructor of a privately nested class outside its owner."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct B {
    ~B();
  };

public:
  static int f() {
    B b;
    return 42;
  }
};
A::B::~B() {}
int main() { return A::f(); }
