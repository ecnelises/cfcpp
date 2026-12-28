/* cf-test
purpose = "Use an explicit template-id even when the first nominated namespace contains only non-templates."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_id.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_id;

int main() { return run(1); }
