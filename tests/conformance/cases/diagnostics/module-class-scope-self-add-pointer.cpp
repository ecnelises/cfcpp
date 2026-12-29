/* cf-test
purpose = "An alias of the current class is not a pointer to that class."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_add_pointer.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_self_add_pointer;
int main() {
  using R = X<int, int>;

  return R{}.f(); // cf-fail
}
