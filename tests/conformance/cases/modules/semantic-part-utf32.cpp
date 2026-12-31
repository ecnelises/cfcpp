/* cf-test
purpose = "Keep supplementary code points as one UTF-32 code unit in a pointer default."
clauses = ["module.unit", "module.import", "dcl.fct.default", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_part_utf32_0.cppm","units/semantic_part_utf32.cppm"]
*/
import semantic_part_utf32;

int main() { return read(); }
