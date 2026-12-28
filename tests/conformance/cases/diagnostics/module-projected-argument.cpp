/* cf-test
purpose = "Keep dependence carried only by a call argument."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_bad_argument.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_projected_bad_argument;
int main() {
  return X<4>{}.f(); // cf-fail
}
