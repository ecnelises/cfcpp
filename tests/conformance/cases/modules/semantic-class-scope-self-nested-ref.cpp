/* cf-test
purpose = "Preserve a const reference nested in a class template argument."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_nested_ref.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_self_nested_ref;
int main() {
  using R = X<int, int>;
  return R{}.f();
}
