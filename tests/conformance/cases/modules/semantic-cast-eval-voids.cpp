/* cf-test
purpose = "Fold discarded-value casts before the final constant."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.fold"]
units = ["units/semantic_cast_eval_voids.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_voids;
struct Target {};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
