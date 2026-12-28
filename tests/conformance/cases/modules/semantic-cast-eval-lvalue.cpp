/* cf-test
purpose = "Keep each named pack element an lvalue through an explicit reference cast."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_lvalue.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_lvalue;
struct Target {
  int accept(int &a, short &b, char &c) { return a + b + c; }
};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
