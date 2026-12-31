/* cf-test
purpose = "Keep the multibyte encoding and type of a UTF-8 default argument."
clauses = ["module.unit", "module.import", "dcl.fct.default", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_part_utf8_0.cppm","units/semantic_part_utf8.cppm"]
*/
import semantic_part_utf8;

int main() { return read(); }
