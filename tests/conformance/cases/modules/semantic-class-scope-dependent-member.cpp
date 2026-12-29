/* cf-test
purpose = "A dependent member type from the same slot gives an equivalent argument."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_dependent_member.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_dependent_member;
int main() {
  using R = X<I, I>;
  return R{}.f();
}
