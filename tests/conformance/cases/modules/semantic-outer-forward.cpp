/* cf-test
purpose = "A type argument forwarded through a named concept keeps its enclosing position."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_forward.cppm"]
mode = "run"
result = 42
*/
import semantic_outer_forward;
int main() {
  using Y = X<int, int>;
  return Y{}.f(0);
}
