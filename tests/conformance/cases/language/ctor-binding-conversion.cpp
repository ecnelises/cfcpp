/* cf-test
purpose = "Keep the persistent lvalue returned by a temporary conversion object."
clauses = ["class.base.init", "dcl.init.ref"]
mode = "run"
result = 42
*/
int n = 42;
struct D {
  operator int &() { return n; }
};
struct A {
  const int &r;
  A() : r(D{}) {}
};
int main() {
  A a;
  return a.r;
}
