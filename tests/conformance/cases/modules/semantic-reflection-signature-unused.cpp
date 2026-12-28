/* cf-test
purpose = "An imported member can still be called for a runtime specialization."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_unused.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_unused;
int main() {
  X<int> a{1};
  return a.f(2);
}
