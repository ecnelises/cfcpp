/* cf-test
purpose = "A copy capture evaluates an omitted argument at closure construction, once per capture."
clauses = ["class.copy.ctor", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int calls;
struct X {
  int value;
  X() : value(0) {}
  X(const X&, int n = ++calls) : value(20 + n) {}
};
int main() {
  X x;
  auto f = [x] { return x.value; };
  return f() + f();
}
