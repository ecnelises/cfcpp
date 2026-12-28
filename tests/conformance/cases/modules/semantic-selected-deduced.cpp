/* cf-test
purpose = "Recover the specialization deduced for a non-exported function called from a public inline body."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_deduced.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_deduced;
int main() { return call(); }
