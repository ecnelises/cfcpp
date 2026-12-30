/* cf-test
purpose = "Reject an indirect reference binding requiring an explicit constructor."
clauses = ["class.conv.ctor", "dcl.init.ref"]
mode = "diagnose"
code = "E.type.conversion"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  explicit C(int (*p)(int)) : n(p(41)) {}
};

int main() {
  const C &c = f; // cf-fail
  return c.n;
}
