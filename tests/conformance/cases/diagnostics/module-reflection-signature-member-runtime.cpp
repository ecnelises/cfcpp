/* cf-test
purpose = "An imported signature still requires a constant argument for a non-static member of a class specialization."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/negative_reflection_signature_member.cppm"]
mode = "diagnose"
code = "E.constexpr"
*/
import negative_reflection_signature_member;
int main() {
  int n = 42;
  return X<decltype(^^::)>{}.f(^^int, n); // cf-fail
}
