/* cf-test
purpose = "Form the qualified reference pattern for each element of a dependent concept-id."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_references.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_references;
int main() { return eval<Accept, int, short>(); }
