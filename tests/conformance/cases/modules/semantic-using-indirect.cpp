/* cf-test
purpose = "Preserve the selected function across two chained using-declarations."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_indirect.cppm"]
mode = "run"
result = 42
*/
import semantic_using_indirect;
int main() { return API::run(1); }
