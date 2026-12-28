/* cf-test
purpose = "Include a non-template already declared when a template overload set is bound."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_mixed.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_mixed;
int main() { return run(1); }
