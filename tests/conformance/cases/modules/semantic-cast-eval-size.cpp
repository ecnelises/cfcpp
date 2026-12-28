/* cf-test
purpose = "Evaluate a fold whose individual cast operands are unevaluated."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.fold"]
units = ["units/semantic_cast_eval_size.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_size;
struct Target {};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
