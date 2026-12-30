/* cf-test
purpose = "A class-scope type alias does not establish a capture context."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
struct X {
  int n;
  using L = decltype([&] { return 42; }); // cf-fail
};
int main() { return 42; }
