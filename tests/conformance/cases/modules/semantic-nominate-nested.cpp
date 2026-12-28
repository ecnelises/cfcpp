/* cf-test
purpose = "Follow transitive using-directives when capturing a dependent call."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_nested;

int main() { return run(1); }
