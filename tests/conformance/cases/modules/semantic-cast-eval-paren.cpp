/* cf-test
purpose = "Pass lvalues through casts to their parenthesized decltype."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_eval_paren.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_paren;
struct Target {
  int accept(int &a, short &b, char &c) { return a + b + c; }
};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
