/* cf-test
purpose = "An imported signature still requires a constant argument for a deduced free function template."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/negative_reflection_signature_function.cppm"]
mode = "diagnose"
code = "E.constexpr"
*/
import negative_reflection_signature_function;
int main() {
  int n = 42;
  return f(^^int, n); // cf-fail
}
