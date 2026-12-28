/* cf-test
purpose = "Two mentions of the same outer parameter identify the same atomic argument."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_same.cppm"]
mode = "run"
result = 42
*/
import semantic_outer_same;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
