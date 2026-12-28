/* cf-test
purpose = "Recover a concrete class specialization as an explicit function template argument."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_class_type.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_class_type;
int main() { return pick(); }
