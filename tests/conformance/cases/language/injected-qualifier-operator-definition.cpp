/* cf-test
purpose = "Define a call operator of a private nested class."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct B {
    int operator()();
  };

public:
  static int f() { return B{}(); }
};
int A::B::operator()() { return 42; }
int main() { return A::f(); }
