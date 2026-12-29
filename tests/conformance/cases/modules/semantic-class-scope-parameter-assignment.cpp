/* cf-test
purpose = "Use the parameter of the defaulted assignment operator in its exception condition."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_assignment.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_assignment;
int main() {
  X<int> x{};
  return noexcept(x = x) ? 42 : 1;
}
