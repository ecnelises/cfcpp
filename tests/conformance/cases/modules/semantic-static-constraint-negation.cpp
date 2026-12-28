/* cf-test
purpose = "An imported conjunction can negate one concept and read the class member in the other."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_negation.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_negation;
int main() {
  using A = X<4>;
  return A{}.f();
}
