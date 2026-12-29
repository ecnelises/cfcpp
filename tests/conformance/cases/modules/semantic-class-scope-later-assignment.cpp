/* cf-test
purpose = "A later static field controls the exception specification of a defaulted assignment operator."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_assignment.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_assignment;
int main() {
  X<int> i;
  X<char> c;
  return noexcept(i = i) && !noexcept(c = c) ? 42 : 1;
}
