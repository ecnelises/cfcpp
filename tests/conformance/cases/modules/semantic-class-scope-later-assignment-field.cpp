/* cf-test
purpose = "An assignment operator can measure a later data member in its exception specification."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_assignment_field.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_assignment_field;
int main() {
  X<int> x{};
  return noexcept(x = x) ? 42 : 1;
}
