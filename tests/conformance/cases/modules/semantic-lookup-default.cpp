/* cf-test
purpose = "Use a default function argument on the selected provider overload."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_default.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_default;

int main() { return run(22); }
