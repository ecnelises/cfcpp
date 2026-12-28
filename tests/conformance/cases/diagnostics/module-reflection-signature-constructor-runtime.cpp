/* cf-test
purpose = "An imported signature still requires a constant argument for a constructor whose only state is an integer."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/negative_reflection_signature_constructor.cppm"]
mode = "diagnose"
code = "E.constexpr"
*/
import negative_reflection_signature_constructor;
int main() {
  int n = 42;
  return X<decltype(^^::)>(^^int, n).n; // cf-fail
}
