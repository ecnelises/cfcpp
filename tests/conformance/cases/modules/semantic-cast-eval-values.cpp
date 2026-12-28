/* cf-test
purpose = "Cast each argument to its corresponding value type inside a fold."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.fold"]
units = ["units/semantic_cast_eval_values.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_values;
struct Target {};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
