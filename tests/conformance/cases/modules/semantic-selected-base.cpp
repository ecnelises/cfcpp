/* cf-test
purpose = "Evaluate a bound function template call in a constexpr base initializer."
clauses = ["module.interface", "over.match", "temp.over", "class.base.init"]
units = ["units/semantic_selected_base.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_base;
int main() { return A{40}.n; }
