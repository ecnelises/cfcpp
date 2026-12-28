/* cf-test
purpose = "Reuse the provider-selected specialization when the importer calls its primary directly."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_reuse.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_reuse;
int main() { return call(19) + amount(19); }
