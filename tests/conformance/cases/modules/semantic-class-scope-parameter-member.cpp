/* cf-test
purpose = "An ordinary member parameter hides the static member in an unevaluated operand."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_member.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_member;
int main() {
  return noexcept(X<int>{}.f(0)) && !noexcept(X<char>{}.f(0)) ? 42 : 1;
}
