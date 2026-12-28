/* cf-test
purpose = "Retain a double constant argument across object and semantic interface emission."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_real.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_real;
int main() { return call(); }
