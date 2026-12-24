/* cf-test
purpose = "An expression inside a conversion rules out a parenthesized parameter identifier."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
struct R {
  int n;
};
int main() {
  R r{20};
  int a(int(r.n) + 1);
  int b(int(a + 1) - 1);
  return a + b;
}
