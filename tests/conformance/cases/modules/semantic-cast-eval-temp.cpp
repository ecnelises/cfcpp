/* cf-test
purpose = "Choose the lvalue overload for the corresponding named argument."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_temp.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_temp;
struct Target {
  int accept(int &&) { return 1; }
  int accept(int &a) { return a; }
};
int main() {
  Target x;
  return eval(x, 42);
}
