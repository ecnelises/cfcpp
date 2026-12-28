/* cf-test
purpose = "Compute the expansion width from the pointer target alone."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_null.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_null;
struct Target {
  int accept(int *a, short *b, char *c) { return !a && !b && !c ? 42 : 2; }
};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
