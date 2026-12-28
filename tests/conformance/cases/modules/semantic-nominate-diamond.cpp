/* cf-test
purpose = "Do not count one function introduced through two namespace paths twice."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_diamond.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_diamond;

int main() { return run(1); }
