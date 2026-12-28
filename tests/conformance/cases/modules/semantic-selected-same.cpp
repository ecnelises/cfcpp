/* cf-test
purpose = "Bind a template-id inside an ordinary function bearing the same name."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_same.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_same;
int main() { return calc(41); }
