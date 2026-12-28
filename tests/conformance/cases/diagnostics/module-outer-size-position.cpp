/* cf-test
purpose = "Keep a dependent size query distinct from a constant parameter of equal value."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_bad_size_position.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_outer_bad_size_position;
int main() {
  using Y = X<int, 4>;
  return Y{}.f(0); // cf-fail
}
