/* cf-test
purpose = "Export enumerators through a using-enum-declaration in the primary interface."
clauses = ["module.unit", "module.import", "enum.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_ue_0.cppm","units/semantic_part_using_ue.cppm"]
*/
import semantic_part_using_ue;

int main() { return int(x); }
