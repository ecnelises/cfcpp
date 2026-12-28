/* cf-test
purpose = "Select a constrained move constructor using the imported static initializer."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_move.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_move;
int main() {
  using A = X<4>;
  A a;
  A b(static_cast<A &&>(a));
  return b.n;
}
