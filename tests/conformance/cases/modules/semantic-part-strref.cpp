/* cf-test
purpose = "Bind a default string to an array reference including its terminator."
clauses = ["module.unit", "module.import", "dcl.fct.default", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_part_strref_0.cppm","units/semantic_part_strref.cppm"]
*/
import semantic_part_strref;

int main() { return read(); }
