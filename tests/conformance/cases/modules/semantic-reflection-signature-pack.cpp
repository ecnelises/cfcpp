/* cf-test
purpose = "Import and escalate a reflection inside a parameter pack after substitution."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_pack;
int main() { return f(42, 1, ^^int); }
