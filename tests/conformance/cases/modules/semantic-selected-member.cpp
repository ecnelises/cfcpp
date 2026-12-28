/* cf-test
purpose = "Use the provider's selected specialization in an inline member with an implicit receiver."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_member.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_member;
int main() { return Data{40}.get(); }
