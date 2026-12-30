/* cf-test
purpose = "Reject binding a reference to an enclosing constant."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.class.local-use"
*/
int main() {
  constexpr int n = 42;
  struct X {
    int x = [=] {
      const int &a = n; // cf-fail
      return a;
    }();
  };
  return X{}.x;
}
