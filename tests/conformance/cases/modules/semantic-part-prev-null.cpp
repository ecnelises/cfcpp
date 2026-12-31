/* cf-test
purpose = "Keep the null pointer default distinct from a symbolic address."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_prev_null_0.cppm","units/semantic_part_prev_null.cppm"]
*/
import semantic_part_prev_null;

int main() { return plus(); }
