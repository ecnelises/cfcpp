/* cf-test
purpose = "Qualify a global fragment function through an extended namespace."
clauses = ["module.reach", "basic.lookup.qual"]
units = ["units/module_fragment_qualified.cppm"]
mode = "run"
result = 42
*/
import module_fragment_qualified;
int main() { return ns::invoke(); }
