/* cf-test
purpose = "Bind a reference parameter to a function without decaying it."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_default_ref_func_0.cppm","units/semantic_part_default_ref_func.cppm"]
*/
import semantic_part_default_ref_func;

int main() { return run(); }
