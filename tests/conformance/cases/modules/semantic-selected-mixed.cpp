/* cf-test
purpose = "Distinguish a selected int specialization from an ordinary overload with the same signature."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_mixed.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_mixed;
int main() { return run(15) + 1; }
