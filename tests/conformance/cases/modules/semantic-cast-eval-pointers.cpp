/* cf-test
purpose = "Add const qualification to the pointee before the imported call."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_pointers.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_pointers;
struct Target {
  int accept(const int *a, const short *b) { return *a + *b; }
};
int main() {
  Target x;
  int a = 13;
  short b = 29;
  return eval(x, &a, &b);
}
