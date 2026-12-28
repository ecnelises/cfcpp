/* cf-test
purpose = "Keep a resolved empty type pack distinct from an ordinary call."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_empty;
int main() { return call(); }
