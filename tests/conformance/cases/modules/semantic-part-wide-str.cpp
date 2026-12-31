/* cf-test
purpose = "Decode an imported wide string default with the width of the selected target."
clauses = ["module.unit", "module.import", "dcl.fct.default", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_part_wide_str_0.cppm","units/semantic_part_wide_str.cppm"]
*/
import semantic_part_wide_str;

int main() { return read(); }
