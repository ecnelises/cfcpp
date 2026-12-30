/* cf-test
purpose = "Reject a constructor mem-initializer using an enclosing local."
clauses = ["basic.def.odr"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  int n = 42;
  struct L {
    int x;
    L() : x(n) {} // cf-fail
  };
  return L{}.x;
}
