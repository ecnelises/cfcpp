/* cf-test
purpose = "Project sizeof of the generic parameter without using an enclosing slot."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
units = ["units/semantic_projected_bad_sizeof_call.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_projected_bad_sizeof_call;
int main() {
  return X<4>{}.f(); // cf-fail
}
