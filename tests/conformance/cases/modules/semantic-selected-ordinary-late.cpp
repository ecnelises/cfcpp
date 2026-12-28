/* cf-test
purpose = "Keep the conversion to long performed before an int overload appeared."
clauses = ["module.interface", "over.match"]
units = ["units/semantic_selected_ordinary_late.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_ordinary_late;
int main() { return call(42); }
