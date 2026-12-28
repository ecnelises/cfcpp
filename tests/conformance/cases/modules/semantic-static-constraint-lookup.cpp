/* cf-test
purpose = "Select an ordinary member using the class constant instead of a hidden namespace constant."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_constraint_lookup.cppm"]
mode = "run"
result = 42
*/
import semantic_static_constraint_lookup;
int main() {
  using A = X<4>;
  return A{}.f();
}
