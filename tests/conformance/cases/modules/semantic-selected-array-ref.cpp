/* cf-test
purpose = "Recover a reference to a bounded array in a resolved template argument."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_array_ref.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_array_ref;
int main() { return pick(); }
