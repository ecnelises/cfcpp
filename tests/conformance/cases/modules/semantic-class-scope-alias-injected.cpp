/* cf-test
purpose = "Qualifying a member alias with the injected class name retains its parameter mapping."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_injected.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_alias_injected;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
