/* cf-test
purpose = "Keep supplementary code points as two UTF-16 code units in a pointer default."
clauses = ["module.unit", "module.import", "dcl.fct.default", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_part_utf16_0.cppm","units/semantic_part_utf16.cppm"]
*/
import semantic_part_utf16;

int main() { return read(); }
