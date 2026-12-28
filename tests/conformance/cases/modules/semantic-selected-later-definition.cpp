/* cf-test
purpose = "Link an inline use of a forward-declared function template to its later definition."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_later_definition.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_later_definition;
int main() { return run(41); }
