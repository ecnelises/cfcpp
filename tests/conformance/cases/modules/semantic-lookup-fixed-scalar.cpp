/* cf-test
purpose = "Distinguish a scalar argument from a dependent type in otherwise identical template-ids."
clauses = ["temp.dep.candidate", "module.reach", "temp.dep"]
units = ["units/semantic_lookup_fixed_scalar.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_fixed_scalar;
int main() { return fixed<int>(X{}) + late<int>(X{}); }
