/* cf-test
purpose = "Combine the enclosing and inline namespaces during qualified lookup."
clauses = ["module.reach", "namespace.def", "temp.dep.candidate"]
units = ["units/semantic_nominate_inline.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_inline;

int main() { return run(1); }
