/* cf-test
purpose = "Stop a cycle of using-directives while retaining every distinct candidate."
clauses = ["module.reach", "namespace.udir", "namespace.qual"]
units = ["units/semantic_nominate_cycle.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_cycle;

int main() { return run(1); }
