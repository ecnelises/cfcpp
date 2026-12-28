/* cf-test
purpose = "A cast to an lvalue reference must preserve the identity of the caller object."
clauses = ["module.import", "expr.static.cast", "temp.variadic"]
units = ["units/semantic_cast_eval_mutate.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_mutate;
struct Target {
  int accept(int &a, short &b) {
    a += b;
    return a;
  }
};
int main() {
  Target x;
  int a = 12;
  short b = 9;
  int n = eval(x, a, b);
  return a + n;
}
