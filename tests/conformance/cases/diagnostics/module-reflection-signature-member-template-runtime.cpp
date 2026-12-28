/* cf-test
purpose = "An imported signature still requires a constant argument for a member template with a separately deduced parameter."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/negative_reflection_signature_member_template.cppm"]
mode = "diagnose"
code = "E.constexpr"
*/
import negative_reflection_signature_member_template;
int main() {
  int n = 42;
  return X<bool>{}.f(^^int, n); // cf-fail
}
