/* cf-test
purpose = "A local class initializer cannot capture an automatic variable of the enclosing function."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  int n = 42;
  struct X {
    int result = [&] { return n; }(); // cf-fail
  };
  X x;
  return x.result;
}
