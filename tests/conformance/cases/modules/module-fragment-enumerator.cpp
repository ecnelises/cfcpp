/* cf-test
purpose = "Expose a scoped enumerator separately from its enumeration."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.qual"]
units = ["units/module_fragment_enumerator.cppm"]
mode = "run"
result = 42
*/
import module_fragment_enumerator;
int main() { return int(ext::answer); }
