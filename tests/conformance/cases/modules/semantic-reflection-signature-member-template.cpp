/* cf-test
purpose = "Import and escalate a member template with a separately deduced parameter after substitution."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_member_template.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_member_template;
int main() { return X<bool>{}.f(^^int, 42); }
