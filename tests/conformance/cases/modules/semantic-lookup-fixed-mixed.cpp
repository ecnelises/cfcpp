/* cf-test
purpose = "A nested explicit class template argument retains its dependence through module import."
clauses = ["temp.dep.candidate", "module.reach", "temp.dep"]
units = ["units/semantic_lookup_fixed_mixed.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_fixed_mixed;
int main() { return fixed<int>(X{}) + late<int>(X{}); }
