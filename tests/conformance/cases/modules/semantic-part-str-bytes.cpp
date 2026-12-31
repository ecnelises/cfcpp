/* cf-test
purpose = "Preserve an embedded null and subsequent code units in a default string."
clauses = ["module.unit", "module.import", "dcl.fct.default", "lex.string"]
mode = "run"
result = 42
units = ["units/semantic_part_str_bytes_0.cppm","units/semantic_part_str_bytes.cppm"]
*/
import semantic_part_str_bytes;

int main() { return read(); }
