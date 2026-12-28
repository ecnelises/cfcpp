/* cf-test
purpose = "A constant can refer to an earlier member and be used by a constrained method."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_chain;
int main() {
  using A = X<4>;
  return A{}.f();
}
