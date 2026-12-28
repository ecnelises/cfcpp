/* cf-test
purpose = "Preserve dependence on a non-type argument nested inside an explicit type argument."
clauses = ["temp.dep.candidate", "module.reach", "temp.dep"]
units = ["units/semantic_lookup_fixed_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_fixed_nested;
int main() { return fixed<42>(X{}) + late<42>(X{}); }
