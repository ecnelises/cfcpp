/* cf-test
purpose = "A disabled, deleted assignment still permits an implicit copy constructor after import."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_deleted_assign.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_deleted_assign;
int main() {
  X<int> a{42};
  auto b = a;
  return b.v;
}
