/* cf-test
purpose = "Order viable templates from different nominated namespaces after substitution."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_pointer;
int v;
int main() { return run(&v); }
