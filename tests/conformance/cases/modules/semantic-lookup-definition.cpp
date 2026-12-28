/* cf-test
purpose = "Keep distinct lookup points for a template declaration and its later definition."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_definition.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_definition;
int main() { return run(1); }
