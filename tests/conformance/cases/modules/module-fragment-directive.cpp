/* cf-test
purpose = "Follow a using-directive declared by a global fragment in a namespace extension."
clauses = ["module.reach", "namespace.udir", "basic.lookup.unqual"]
units = ["units/module_fragment_directive.cppm"]
mode = "run"
result = 42
*/
import module_fragment_directive;
int main() { return api::now(); }
