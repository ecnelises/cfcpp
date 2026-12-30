/* cf-test
purpose = "Reject using an enclosing automatic variable in an init-capture."
clauses = ["basic.def.odr"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  int n = 42;
  struct L {
    int inc(int i) { return i + 2; }
    int f(int a) {
      return [x = n] { return x; }(); // cf-fail
    }
  };
  return L{}.f(40);
}
