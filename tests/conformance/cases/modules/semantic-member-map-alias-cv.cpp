/* cf-test
purpose = "Keep qualification supplied by the defining type of a class alias."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_cv.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_cv;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
