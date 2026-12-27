/* cf-test
purpose = "Direct initialization can select an explicit abbreviated constructor template."
clauses = ["dcl.fct", "temp.mem", "class.ctor"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  explicit Value(auto x) : n(x) {}
};
int main() { return Value{42}.n; }
