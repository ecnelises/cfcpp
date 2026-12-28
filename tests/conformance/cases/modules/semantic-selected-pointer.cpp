/* cf-test
purpose = "Keep the cv-qualified pointee when importing an explicit type argument."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_pointer;
int main() { return call(); }
