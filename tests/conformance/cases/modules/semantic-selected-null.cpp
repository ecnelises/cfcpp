/* cf-test
purpose = "Restore the type and value of a null template argument."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_null.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_null;
int main() { return pick(); }
