/* cf-test
purpose = "Preserve global qualification on a call through using-directives."
clauses = ["module.reach", "namespace.udir", "namespace.qual"]
units = ["units/semantic_nominate_abs.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_abs;

int main() { return run(1); }
