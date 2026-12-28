/* cf-test
purpose = "Recover every folded integer in an explicit value pack."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_values.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_values;
int main() { return call(); }
