/* cf-test
purpose = "Bind each forwarded argument to the rvalue overload across an import."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_move.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_move;
struct Target {
  int accept(int &&a, short &&b, char &&c) { return a + b + c; }
};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
