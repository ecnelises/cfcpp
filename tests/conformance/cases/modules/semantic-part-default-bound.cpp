/* cf-test
purpose = "Keep the bound of a module array passed by reference through a default."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_default_bound_0.cppm","units/semantic_part_default_bound.cppm"]
*/
import semantic_part_default_bound;

int main() { return next(); }
