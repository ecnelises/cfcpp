/* cf-test
purpose = "A static function parameter takes precedence over the static class member."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_static.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_static;
int main() {
  return noexcept(X<int>::f(0)) && !noexcept(X<char>::f(0)) ? 42 : 1;
}
