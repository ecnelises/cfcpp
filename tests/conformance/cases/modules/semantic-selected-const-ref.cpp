/* cf-test
purpose = "Rebind a deduction through a reference to const in a provider-resolved call."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_const_ref.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_const_ref;
int main() { return call(40); }
