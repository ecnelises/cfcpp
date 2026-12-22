/* cf-test
purpose = "Each delegating body runs after the preceding target body"
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct A {
  int n;
  A(int a, int b) : n(a + b) {}
  A(int a) : A{a, 1} { ++n; }
  A() : A(39) { ++n; }
};
int main() { return A{}.n; }
