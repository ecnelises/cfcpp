/* cf-test
purpose = "Recover the declared alias target when choosing a converting constructor."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_ctor.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_ctor;
int main() {
  using Y = X<int>;
  return Y(0).result;
}
