/* cf-test
purpose = "Prevent a later ordinary overload from redirecting a call that selected a template."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_later.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_later;
int main() { return call(40); }
