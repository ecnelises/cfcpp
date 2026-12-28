/* cf-test
purpose = "Respect the point of definition for a qualified provider call."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_qualified_late.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_qualified_late;
int main() { return run(1); }
