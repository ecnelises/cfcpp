/* cf-test
purpose = "A constrained move assignment uses the member that belongs to the imported class."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_move_assignment.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_move_assignment;
int main() {
  using A = X<4>;
  A a;
  A b;
  a.n = 42;
  b = static_cast<A &&>(a);
  return b.n;
}
