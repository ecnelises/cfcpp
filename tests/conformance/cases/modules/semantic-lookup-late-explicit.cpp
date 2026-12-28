/* cf-test
purpose = "Apply the lookup cutoff to a function call with explicit template arguments."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_late_explicit.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_late_explicit;
int main() { return run(1); }
