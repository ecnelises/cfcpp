/* cf-test
purpose = "A comparison parameter shadows the class member in the conditional exception specification."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_equality.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_equality;
int main() {
  X<int> x{};
  return noexcept(x == x) ? 42 : 1;
}
