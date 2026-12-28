/* cf-test
purpose = "Recover all deduced elements of a template parameter pack in a resolved call."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_pack;
int main() { return call(20); }
