/* cf-test
purpose = "Exclude non-templates from every provider path for an empty template argument list."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_empty;

int main() { return run(1); }
