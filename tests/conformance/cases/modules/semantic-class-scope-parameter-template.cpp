/* cf-test
purpose = "Use the function template argument in a query on a member template parameter."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_template.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_template;
int main() {
  return noexcept(X<int>{}.f(1)) && !noexcept(X<int>{}.f('a')) ? 42 : 1;
}
