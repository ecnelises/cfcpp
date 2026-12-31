/* cf-test
purpose = "Retain a function binding in a default member initializer."
clauses = ["module.unit", "module.import", "class.base.init"]
mode = "run"
result = 42
units = ["units/semantic_part_fn_member_0.cppm","units/semantic_part_fn_member.cppm"]
*/
import semantic_part_fn_member;

int main() {
  Entry e{};
  return e.read();
}
