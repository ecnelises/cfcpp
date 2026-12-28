/* cf-test
purpose = "Retain the overload set selected through a namespace alias."
clauses = ["module.reach", "namespace.udir", "namespace.qual"]
units = ["units/semantic_nominate_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_alias;

int main() { return run(1); }
