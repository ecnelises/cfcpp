/* cf-test
purpose = "Apply function decay to the chosen default callback after import."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_default_fn_0.cppm","units/semantic_part_default_fn.cppm"]
*/
import semantic_part_default_fn;

int main() { return plus(); }
