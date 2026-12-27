/* cf-test
purpose = "A qualified constructor template definition keeps the initializer list."
clauses = ["dcl.fct", "temp.mem", "class.ctor", "temp.over.link"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  Value(auto x);
};
Value::Value(auto n) : n(n) {}
int main() { return Value(42).n; }
