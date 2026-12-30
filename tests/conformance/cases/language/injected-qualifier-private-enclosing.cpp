/* cf-test
purpose = "Define a doubly nested class through a private intermediate qualifier."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct B {
    struct C;
  };

public:
  static int f();
};
struct A::B::C {
  int n = 42;
};
int A::f() { return B::C{}.n; }
int main() { return A::f(); }
