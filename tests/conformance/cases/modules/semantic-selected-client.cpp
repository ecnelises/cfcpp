/* cf-test
purpose = "Do not add the importer's same-named global function to a resolved inline call."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_client.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_client;
int add(int) { return 0; }
int main() { return run(41); }
