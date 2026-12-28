/* cf-test
purpose = "A using-declaration between a forward declaration and the definition is visible."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_def.cppm"]
mode = "run"
result = 42
*/
import semantic_using_def;
int main() { return API::run(1); }
