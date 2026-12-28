/* cf-test
purpose = "Keep a later function template out of an ordinary provider call."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_late_template.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_late_template;

int main() { return run(1); }
