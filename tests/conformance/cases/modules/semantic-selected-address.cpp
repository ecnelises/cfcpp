/* cf-test
purpose = "Preserve a function pointer type used as an explicit template argument."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_address.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_address;
int main() { return pick(); }
