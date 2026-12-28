/* cf-test
purpose = "Separate the enclosing value from both explicit call parameter types."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_bad_multi_call.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_projected_bad_multi_call;
int main() {
  return X<4>{}.f(); // cf-fail
}
