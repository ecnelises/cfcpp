/* cf-test
purpose = "Keep the deduced width of a non-type template parameter after folding."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_auto.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_auto;
int main() { return pick(); }
