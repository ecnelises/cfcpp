/* cf-test
purpose = "Substitute a class pack length into a condition from an independent interface."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_pack;
int main() {
  using A = X<int, char>;
  return A{}.f();
}
