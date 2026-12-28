/* cf-test
purpose = "Combine ordinary candidates nominated by two provider namespaces."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_pair.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_pair;

int main() { return run(1); }
