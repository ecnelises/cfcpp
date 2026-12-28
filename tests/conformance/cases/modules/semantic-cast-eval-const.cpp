/* cf-test
purpose = "Bind arguments to const references through an imported dependent cast."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_const.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_const;
struct Target {
  int accept(int const &a, short const &b, char const &c) { return a + b + c; }
};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
