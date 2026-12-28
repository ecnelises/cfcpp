/* cf-test
purpose = "A dependent type argument changes ADL even when the value argument is fixed."
clauses = ["temp.dep.candidate", "module.reach", "temp.dep"]
units = ["units/semantic_lookup_fixed_type.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_fixed_type;
int main() { return fixed<int>(X{}) + late<int>(X{}); }
