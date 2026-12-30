/* cf-test
purpose = "Use a protected enumerator through its declaring base."
clauses = ["class.access", "class.protected"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {
  static int f() { return A::v; }
};
int main() { return B::f(); }
