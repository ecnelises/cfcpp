/* cf-test
purpose = "Bind the type of a dependent static cast through a member alias before comparing constant arguments."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_cast.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_cast;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
