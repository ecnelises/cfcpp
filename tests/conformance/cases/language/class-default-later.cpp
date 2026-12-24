/* cf-test
purpose = "Bind a static member call declared after the default and evaluate it for each invocation."
clauses = ["class.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
int count = 0;
struct S {
  static int get(int n = next()) { return n; }
  static int next() { return ++count; }
};
int main() {
  int a = S::get();
  int b = S::get(39);
  return a + b + S::get();
}
