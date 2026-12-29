/* cf-test
purpose = "Evaluate the exception condition using a later static data member."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_method.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_method;
int main() {
  return noexcept(X<int>{}.f()) && !noexcept(X<char>{}.f()) ? 42 : 1;
}
