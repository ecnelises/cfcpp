/* cf-test
purpose = "Import and escalate a non-static member of a class specialization after substitution."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_member.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_member;
int main() { return X<decltype(^^::)>{}.f(^^int, 42); }
