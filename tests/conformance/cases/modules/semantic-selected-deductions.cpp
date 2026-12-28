/* cf-test
purpose = "Keep separate deductions for two calls to the same primary in one inline definition."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_deductions.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_deductions;
int main() { return call(); }
