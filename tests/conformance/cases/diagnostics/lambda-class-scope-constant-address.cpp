/* cf-test
purpose = "Reject taking the address of the enclosing constant."
clauses = ["expr.prim.lambda.capture", "basic.def.odr"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  constexpr int n = 42;
  struct L {
    int x = [&] { return *&n; }(); // cf-fail
  };
  return L{}.x;
}
