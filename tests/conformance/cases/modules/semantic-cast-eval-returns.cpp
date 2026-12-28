/* cf-test
purpose = "Choose the rvalue overload for a dependent xvalue after import."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_returns.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_returns;
struct Target {
  int accept(int &&a) { return a; }
  int accept(int &) { return 1; }
};
int main() {
  Target x;
  return eval(x, 42);
}
