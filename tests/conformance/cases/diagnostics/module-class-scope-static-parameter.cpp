/* cf-test
purpose = "A static member reached through an alias is distinct from its initializer parameter."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_static_parameter.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_static_parameter;
int main() {
  using R = X<4, 4>;

  return R{}.f(); // cf-fail
}
