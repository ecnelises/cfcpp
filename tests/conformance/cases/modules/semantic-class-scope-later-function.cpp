/* cf-test
purpose = "A method exception specification can call a later static constexpr function."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_function.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_function;
int main() {
  return noexcept(X<int>{}.f()) && !noexcept(X<char>{}.f()) ? 42 : 1;
}
