/* cf-test
purpose = "Collapse forwarding references independently for lvalues and prvalues."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_forward.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_forward;
struct Target {
  int accept(int &a, short &&b, char &c) { return a + b + c; }
};
int main() {
  Target x;
  int a = 10;
  char c = 20;
  return eval(x, a, short(12), c);
}
