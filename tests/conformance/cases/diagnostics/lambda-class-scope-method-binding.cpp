/* cf-test
purpose = "Reject implicit capture of a structured binding from an enclosing function."
clauses = ["basic.def.odr"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  struct S {
    int i;
  };
  auto [n] = S{42};
  struct L {
    int m() {
      return [&] { return n; }(); // cf-fail
    }
  };
  return L{}.m();
}
