/* cf-test
purpose = "Keep parenthesized parameters with default arguments and references based on decltype."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
static int x = 20;
int add(int a, int &b) { return a + b; }
int main() {
  int add(int(a), decltype(x) &b = x);
  return add(22);
}
