/* cf-test
purpose = "Use the original introduction point for a function brought in by a using-declaration."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_using_alias;
int main() { return API::run(1); }
