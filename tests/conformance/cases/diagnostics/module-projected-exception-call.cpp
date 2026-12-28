/* cf-test
purpose = "Reconstruct a dependent noexcept operand when projecting a lambda call."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_bad_exception_call.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_projected_bad_exception_call;
int main() {
  return X<4>{}.f(); // cf-fail
}
