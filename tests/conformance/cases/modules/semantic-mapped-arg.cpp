/* cf-test
purpose = "Read the static member of a fixed specialization with a converted constant template argument."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_arg.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_arg;
int main() { return choose(0); }
