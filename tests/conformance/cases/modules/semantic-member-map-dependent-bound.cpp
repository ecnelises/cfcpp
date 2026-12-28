/* cf-test
purpose = "An imported alias for an array keeps its enclosing parameter as the bound."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_dependent_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_dependent_bound;
int main() {
  using Y = X<int, 3>;
  return Y{}.f(0);
}
