/* cf-test
purpose = "Use a template introduced by a using-declaration in an explicit template-id."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_aliasid.cppm"]
mode = "run"
result = 42
*/
import semantic_using_aliasid;
int main() { return API::run(1); }
