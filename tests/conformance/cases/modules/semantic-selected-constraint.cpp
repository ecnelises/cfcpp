/* cf-test
purpose = "Keep the provider's selected primary even when a more constrained overload follows."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_constraint.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_constraint;
int main() { return call(40); }
