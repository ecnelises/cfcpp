/* cf-test
purpose = "Substitute the constructor parameter into a call to the selected function template."
clauses = ["module.interface", "over.match", "temp.over", "class.base.init"]
units = ["units/semantic_selected_constructor.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_constructor;
int main() { return Result{40}.n; }
