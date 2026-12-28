/* cf-test
purpose = "Keep the original binding of the class argument used by the init-capture."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_bad_init_capture.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_projected_bad_init_capture;
int main() {
  return X<4>{}.f(); // cf-fail
}
