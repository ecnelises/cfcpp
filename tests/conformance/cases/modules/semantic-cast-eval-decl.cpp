/* cf-test
purpose = "Evaluate casts based on declared function parameter types."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "dcl.type.decltype"]
units = ["units/semantic_cast_eval_decl.cppm"]
mode = "run"
result = 42
*/
import semantic_cast_eval_decl;
struct Target {
  int accept(int &&a, short &&b, char &&c) { return a + b + c; }
};
int main() {
  Target x;
  return eval(x, 10, short(12), char(20));
}
