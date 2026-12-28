/* cf-test
purpose = "The more constrained member template wins when both read the same static member."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_method_order.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_method_order;
int main() {
  using A = X<4>;
  return A{}.f(42);
}
