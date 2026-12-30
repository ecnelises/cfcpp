/* cf-test
purpose = "Reject access to a parameter of the enclosing function from a method."
clauses = ["basic.def.odr"]
mode = "diagnose"
code = "E.class.local-use"
*/
int f(int n) {
  struct L {
    int m() { return n; } // cf-fail
  };
  return L{}.m();
}
int main() { return f(42); }
