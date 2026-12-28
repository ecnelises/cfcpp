/* cf-test
purpose = "An imported signature still requires a constant argument for a reflection inside a parameter pack."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/negative_reflection_signature_pack.cppm"]
mode = "diagnose"
code = "E.constexpr"
*/
import negative_reflection_signature_pack;
int main() {
  int n = 42;
  return f(n, 1, ^^int); // cf-fail
}
