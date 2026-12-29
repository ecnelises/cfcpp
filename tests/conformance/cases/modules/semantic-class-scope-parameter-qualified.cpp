/* cf-test
purpose = "Qualified lookup selects a class member next to an unqualified parameter of the same name."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_qualified.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_qualified;
int main() {
  return noexcept(X<int>{}.f(0)) && !noexcept(X<char>{}.f(0)) ? 42 : 1;
}
