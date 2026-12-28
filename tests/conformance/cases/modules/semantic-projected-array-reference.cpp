/* cf-test
purpose = "A reference to the bound array has the size of its referent."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_array_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_array_reference;
int main() { return choose(0); }
