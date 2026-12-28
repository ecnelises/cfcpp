/* cf-test
purpose = "Keep the owning declaration of a function template selected through a using-declaration."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_using.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_using;
int main() { return call(40); }
