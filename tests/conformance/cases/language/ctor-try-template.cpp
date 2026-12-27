/* cf-test
purpose = "An abbreviated constructor definition retains its initializer list and handlers during template substitution."
clauses = ["except.pre", "except.handle", "dcl.fct", "temp.mem"]
mode = "run"
result = 42
*/
int seen;
struct Value {
  int n;
  explicit Value(auto x);
};
int fail(int x) { throw x; }
Value::Value(auto x) try : n{fail(x)} {
} catch (int y) {
  seen = x + y;
}
int main() {
  try {
    Value v(21);
  } catch (int) {
    return seen;
  }
  return 1;
}
