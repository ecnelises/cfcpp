/* cf-test
purpose = "A zero-width expansion leaves only the fixed first argument."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_empty;
struct Target {
  int accept(int a) { return a; }
};
int main() {
  Target x;
  return eval(x);
}
