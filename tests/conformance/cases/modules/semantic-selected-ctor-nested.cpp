/* cf-test
purpose = "Defer a constructor initializer until ordinary helpers used through its specialization are available."
clauses = ["module.interface", "over.match", "temp.over", "class.base.init"]
units = ["units/semantic_selected_ctor_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_ctor_nested;
int main() { return A{40}.x; }
