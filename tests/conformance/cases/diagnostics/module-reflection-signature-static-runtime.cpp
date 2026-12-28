/* cf-test
purpose = "An imported signature still requires a constant argument for a static member taking a reference to a reflection."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/negative_reflection_signature_static.cppm"]
mode = "diagnose"
code = "E.constexpr"
*/
import negative_reflection_signature_static;
int main() {
  int n = 42;
  return X<decltype(^^::)>::f(^^int, n); // cf-fail
}
