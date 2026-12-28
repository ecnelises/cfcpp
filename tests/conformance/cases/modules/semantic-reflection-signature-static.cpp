/* cf-test
purpose = "Import and escalate a static member taking a reference to a reflection after substitution."
clauses = ["module.import", "basic.types.general", "expr.const.imm", "temp.inst"]
years = [26]
units = ["units/semantic_reflection_signature_static.cppm"]
mode = "run"
result = 42
*/
import semantic_reflection_signature_static;
int main() { return X<decltype(^^::)>::f(^^int, 42); }
