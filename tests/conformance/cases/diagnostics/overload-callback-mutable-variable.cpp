/* cf-test
purpose = "Reject binding a class temporary to a mutable lvalue reference."
clauses = ["dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};

int main() {
  C &c = f; // cf-fail
  return c.n;
}
