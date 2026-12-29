/* cf-test
purpose = "Evaluate sizeof on a non-static data member declared after the method."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_field.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_field;
int main() {
  return noexcept(X<int>{}.f()) && !noexcept(X<char>{}.f()) ? 42 : 1;
}
