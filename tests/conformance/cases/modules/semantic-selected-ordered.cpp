/* cf-test
purpose = "Preserve the more constrained template selected by the provider for an int argument."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_ordered.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_ordered;
int main() { return call(40); }
