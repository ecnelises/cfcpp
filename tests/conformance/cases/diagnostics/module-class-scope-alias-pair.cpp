/* cf-test
purpose = "Two injected-name-qualified aliases for different parameters keep distinct mappings."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_pair.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_alias_pair;
int main() {
  using Y = X<int, int>;
  return Y{}.f(); // cf-fail
}
