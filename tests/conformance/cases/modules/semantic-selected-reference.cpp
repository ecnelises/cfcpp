/* cf-test
purpose = "Preserve a reference to a qualified type in a resolved template-id."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_reference;
int main() { return call(); }
