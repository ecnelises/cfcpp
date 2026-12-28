/* cf-test
purpose = "Recover a folded scoped enumeration argument with its provider-owned type."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_enum.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_enum;
int main() { return pick(); }
