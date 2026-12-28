/* cf-test
purpose = "A compound value argument makes a template-id dependent with a fixed function argument."
clauses = ["temp.dep.candidate", "module.reach", "temp.dep"]
units = ["units/semantic_lookup_fixed_value.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_fixed_value;
int main() { return fixed<41>(X{}) + late<41>(X{}); }
