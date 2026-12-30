/* cf-test
purpose = "Use an inherited protected enumerator from a derived member."
clauses = ["class.access", "class.access.base"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {
  static int f() { return v; }
};
int main() { return B::f(); }
