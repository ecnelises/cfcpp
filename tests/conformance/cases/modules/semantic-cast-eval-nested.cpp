/* cf-test
purpose = "Bind a second reference to each forwarded argument."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_nested;
struct Target {
  int accept(int const &a, short const &b, char const &c) { return a + b + c; }
};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
