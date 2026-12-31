/* cf-test
purpose = "Preserve a default member initializer taking the address of a module variable."
clauses = ["module.unit", "module.import", "class.base.init"]
mode = "run"
result = 42
units = ["units/semantic_part_ptr_member_0.cppm","units/semantic_part_ptr_member.cppm"]
*/
import semantic_part_ptr_member;

int main() {
  Entry e{};
  ++n;
  return *e.v;
}
