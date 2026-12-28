/* cf-test
purpose = "Preserve each reference type within an evaluated arithmetic fold."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.fold"]
units = ["units/semantic_cast_eval_fold.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_fold;
struct Target {};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
