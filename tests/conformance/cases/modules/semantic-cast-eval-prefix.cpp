/* cf-test
purpose = "Preserve a leading argument before the forwarded pack."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_prefix.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_prefix;
struct Target {
  int accept(int a, short &&b, char &&c) { return a + b + c; }
};
int main() {
  Target x;
  return eval(x, short(12), char(20));
}
