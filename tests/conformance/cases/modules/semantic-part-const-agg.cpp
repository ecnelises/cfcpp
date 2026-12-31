/* cf-test
purpose = "Materialize an aggregate default for a const reference after import."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_const_agg_0.cppm","units/semantic_part_const_agg.cppm"]
*/
import semantic_part_const_agg;

int main() { return plus(); }
