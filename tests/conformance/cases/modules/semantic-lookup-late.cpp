/* cf-test
purpose = "Exclude an ordinary overload introduced after the template definition."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_late.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_late;

int main() { return run(1); }
