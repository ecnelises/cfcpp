/* cf-test
purpose = "An unused deleted member permits an ordinary field type after import."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_deleted_method.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_deleted_method;
int main() {
  X<int> a{42};
  return a.v;
}
