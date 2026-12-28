/* cf-test
purpose = "The template-head constraint of a member keeps its class constant."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_method_head.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_method_head;
int main() {
  using A = X<4>;
  return A{}.f(42);
}
