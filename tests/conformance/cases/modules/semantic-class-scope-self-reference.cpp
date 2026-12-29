/* cf-test
purpose = "A const reference to the current instantiation matches a reference to its template-id."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_self_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_self_reference;
int main() {
  using Y = X<int>;
  return Y{}.f();
}
