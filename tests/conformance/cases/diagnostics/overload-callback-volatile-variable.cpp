/* cf-test
purpose = "Reject a volatile const class lvalue reference initialized from a function overload set."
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
  const volatile C &c = f; // cf-fail
  return c.n;
}
