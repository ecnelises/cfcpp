/* cf-test
purpose = "Recognize a single function template introduced through two different using-declarations."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_same.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_same;

int main() { return run(1); }
