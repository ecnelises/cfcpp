/* cf-test
purpose = "Reapply pointer arithmetic to a string literal after import."
clauses = ["module.unit", "module.import", "dcl.fct.default", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_part_str_offset_0.cppm","units/semantic_part_str_offset.cppm"]
*/
import semantic_part_str_offset;

int main() { return read(); }
