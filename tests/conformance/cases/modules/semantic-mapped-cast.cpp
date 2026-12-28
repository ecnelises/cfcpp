/* cf-test
purpose = "Keep the destination type of a functional cast in an imported concept."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_cast.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_cast;
int main() { return choose(0); }
