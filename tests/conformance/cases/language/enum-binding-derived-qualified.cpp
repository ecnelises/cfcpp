/* cf-test
purpose = "Name a protected enumerator through the derived class."
clauses = ["class.access", "class.protected"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {
  static int f() { return B::v; }
};
int main() { return B::f(); }
