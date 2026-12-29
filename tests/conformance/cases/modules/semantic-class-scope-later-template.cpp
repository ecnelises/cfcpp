/* cf-test
purpose = "A static member template combines class and function arguments in its exception specification."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_template.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_template;
int main() {
  return noexcept(X<int>::f<char>()) && !noexcept(X<char>::f<char>()) ? 42 : 1;
}
