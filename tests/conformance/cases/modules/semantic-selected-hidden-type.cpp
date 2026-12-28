/* cf-test
purpose = "Bind the template argument to the provider's unexported record."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_hidden_type.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_hidden_type;
int main() { return call(); }
