/* cf-test
purpose = "A later type alias participates in a complete-class exception specification."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_type.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_type;
int main() {
  return noexcept(X<int>{}.f()) && !noexcept(X<char>{}.f()) ? 42 : 1;
}
