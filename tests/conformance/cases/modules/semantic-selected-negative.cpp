/* cf-test
purpose = "Preserve a negative integral constant in a resolved template-id."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_negative.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_negative;
int main() { return call(); }
