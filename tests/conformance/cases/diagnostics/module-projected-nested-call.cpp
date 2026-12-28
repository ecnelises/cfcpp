/* cf-test
purpose = "A nested closure returned by a class member still depends on the class."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_bad_nested_call.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_projected_bad_nested_call;
int main() {
  return X<4>{}.f(); // cf-fail
}
