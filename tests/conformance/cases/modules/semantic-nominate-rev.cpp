/* cf-test
purpose = "Keep lookup independent of the order of two using-directives."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_rev.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_rev;

int main() { return run(1); }
