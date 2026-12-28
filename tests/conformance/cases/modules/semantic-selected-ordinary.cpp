/* cf-test
purpose = "Preserve each selected function in a pair of calls to an overloaded ordinary name."
clauses = ["module.interface", "over.match"]
units = ["units/semantic_selected_ordinary.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_ordinary;
int main() { return call(20) + 1; }
