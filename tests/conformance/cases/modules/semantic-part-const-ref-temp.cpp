/* cf-test
purpose = "Materialize a scalar default for a const reference after import."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_const_ref_temp_0.cppm","units/semantic_part_const_ref_temp.cppm"]
*/
import semantic_part_const_ref_temp;

int main() { return f(); }
