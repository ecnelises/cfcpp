/* cf-test
purpose = "Preserve the explicit argument of a call whose function parameter cannot deduce that type."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_explicit.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_explicit;
int main() { return call(); }
