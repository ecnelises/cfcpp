/* cf-test
purpose = "Retain a resolved call with no elements in the constant parameter pack."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_empty_values.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_empty_values;
int main() { return call(); }
