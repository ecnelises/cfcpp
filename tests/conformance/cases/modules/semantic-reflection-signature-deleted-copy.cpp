/* cf-test
purpose = "A disabled, deleted copy declaration permits an ordinary default construction after import."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_deleted_copy.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_deleted_copy;
int main() {
  X<int> x;
  x.v = 42;
  return x.v;
}
