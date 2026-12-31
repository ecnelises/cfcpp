/* cf-test
purpose = "Merge defaults for the selected member overload without redeclaring the class."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_member_0.cppm","units/semantic_part_member.cppm"]
*/
import semantic_part_member;

int main() {
  Op op;
  return op.apply();
}
