/* cf-test
purpose = "Both non-member comparison operands are visible in its exception specification."
clauses = ["module.import", "except.spec", "class.compare.default"]
units = ["units/semantic_class_scope_parameter_friend.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_friend;
int main() {
  X<int> x{};
  return noexcept(x == x) ? 42 : 1;
}
