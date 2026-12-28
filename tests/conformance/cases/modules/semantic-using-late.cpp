/* cf-test
purpose = "A later using-declaration cannot change ordinary lookup at the template definition."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_late.cppm"]
mode = "run"
result = 42
*/
import semantic_using_late;
int main() { return API::run(1); }
