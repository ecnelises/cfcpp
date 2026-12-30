/* cf-test
purpose = "Allow a definition of a static data member of a private nested class."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct B {
    static int n;
  };

public:
  static int f() { return B::n; }
};
int A::B::n = 42;
int main() { return A::f(); }
