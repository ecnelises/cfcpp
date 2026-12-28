/* cf-test
purpose = "Preserve an unparenthesized dependent qualified-id when forming a data member pointer."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_member.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_member;
int main() {
  Field<int> obj{42};
  return obj.*pointer<int>();
}
