/* cf-test
purpose = "Reject returning a reference to an enclosing constant."
clauses = ["basic.def.odr"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  constexpr int n = 42;
  struct L {
    const int &f() { return n; } // cf-fail
  };
  return L{}.f();
}
