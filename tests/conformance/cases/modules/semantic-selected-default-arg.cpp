/* cf-test
purpose = "Rebind a function template specialization in a default function argument."
clauses = ["module.interface", "over.match", "temp.over"]
units = ["units/semantic_selected_default_arg.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_default_arg;
int main() { return call(); }
