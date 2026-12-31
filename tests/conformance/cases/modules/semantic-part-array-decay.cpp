/* cf-test
purpose = "Decay a module array for a default pointer argument."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_array_decay_0.cppm","units/semantic_part_array_decay.cppm"]
*/
import semantic_part_array_decay;

int main() { return get(); }
