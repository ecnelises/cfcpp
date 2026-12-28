/* cf-test
purpose = "Keep a later non-template out of a provider call to a template."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_late_function.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_late_function;

int main() { return run(1); }
