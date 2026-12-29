/* cf-test
purpose = "Initialize the sole data member from a mixed member declaration."
clauses = ["dcl.decl"]
mode = "run"
result = 42
*/
struct A {
  int a, f();
};
int A::f() { return a; }
int main() {
  A a{42};
  return a.f();
}
