/* cf-test
purpose = "Restore a selected specialization in a default member initializer."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_field.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_field;
int main() {
  Data v;
  return v.x;
}
