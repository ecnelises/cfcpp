/* cf-test
purpose = "Select an exact match from three nominated overload sets."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_three.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_three;

int main() { return run(1); }
