/* cf-test
purpose = "Parse an inline specifier before the aliased qualifier."
clauses = ["class.qual", "class.ctor"]
mode = "run"
result = 42
*/
struct A {
  A();
  int n;
};
using B = A;
inline B::A() : n(42) {}
int main() { return B{}.n; }
