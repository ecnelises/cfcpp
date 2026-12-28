/* cf-test
purpose = "Bind a qualified function to the overload sets nominated by its qualifier."
clauses = ["module.reach", "namespace.udir", "namespace.qual"]
units = ["units/semantic_nominate_qual.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_qual;

int main() { return run(1); }
