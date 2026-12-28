/* cf-test
purpose = "Import and escalate a constructor whose only state is an integer after substitution."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_constructor.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_constructor;
int main() { return X<decltype(^^::)>(^^int, 42).n; }
