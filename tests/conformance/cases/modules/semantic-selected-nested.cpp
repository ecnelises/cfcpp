/* cf-test
purpose = "Rebind nested calls to two distinct constant arguments of one function template."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_nested;
int main() { return call(39); }
