/* cf-test
purpose = "Find a viable constrained copy constructor after import."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_copy.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_copy;
int main() {
  using A = X<4>;
  A a;
  A b(a);
  return b.n;
}
