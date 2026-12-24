/* cf-test
purpose = "Keep a volatile access and an effectful argument under inverse operations."
clauses = ["intro.execution", "conv.lval", "expr.add", "expr.call"]
mode = "run"
result = 42
*/
volatile int v = 40;
int calls;
int next() {
  ++calls;
  return v;
}
int f(int x) {
  int y = v;
  return (x + y) - y + 2;
}
int main() { return f(next()) == 42 && calls == 1 ? 42 : 0; }
