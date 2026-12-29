/* cf-test
purpose = "A class parameter retains its own slot when its default is used."
clauses = ["module.import", "temp.constr.atomic", "temp.param"]
units = ["units/semantic_class_scope_default_slot.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_slot;
int main() {
  using R = X<int>;
  return R{}.f();
}
