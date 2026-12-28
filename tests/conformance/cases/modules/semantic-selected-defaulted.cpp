/* cf-test
purpose = "Keep the default type chosen for a provider call with an explicit empty argument list."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_defaulted.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_defaulted;
int main() { return call(); }
