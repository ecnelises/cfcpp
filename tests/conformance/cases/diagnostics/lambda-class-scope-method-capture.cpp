/* cf-test
purpose = "Reject implicit capture from the enclosing function in a local class method."
clauses = ["basic.def.odr"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  int n = 42;
  struct L {
    int inc(int i) { return i + 2; }
    int f(int a) {
      return [&] { return n; }(); // cf-fail
    }
  };
  return L{}.f(40);
}
