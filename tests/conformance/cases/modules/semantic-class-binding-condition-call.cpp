/* cf-test
purpose = "The exception condition calls a constexpr helper in the current specialization."
clauses = ["module.import", "class.static.mfct", "except.spec"]
units = ["units/semantic_class_binding_condition_call.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_condition_call;
int main() {
  return noexcept(X<int>{}.f()) && !noexcept(X<char>{}.f()) ? 42 : 1;
}
