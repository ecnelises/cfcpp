/* cf-test
purpose = "Name an extended global namespace through an alias inside the module."
clauses = ["module.reach", "namespace.alias", "namespace.udecl"]
units = ["units/module_fragment_aliases.cppm"]
mode = "run"
result = 42
*/
import module_fragment_aliases;
int main() { return api::get(api::Number{42}); }
