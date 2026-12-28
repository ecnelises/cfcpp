/* cf-test
purpose = "Import and escalate a deduced free function template after substitution."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_function.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_function;
int main() { return f(^^int, 42); }
