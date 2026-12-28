/* cf-test
purpose = "Compare the alignment of a member alias with the alignment of the enclosing parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_align.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_align;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
