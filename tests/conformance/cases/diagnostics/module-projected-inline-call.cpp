/* cf-test
purpose = "An immediately called generic lambda in a member initializer has a dependent class type."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_bad_inline_call.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_projected_bad_inline_call;
int main() {
  return X<4>{}.f(); // cf-fail
}
