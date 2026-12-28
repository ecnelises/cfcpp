/* cf-test
purpose = "The target type alone can determine the number of fold terms."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.fold"]
units = ["units/semantic_cast_eval_castonly.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_castonly;
struct Target {};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
