/* cf-test
purpose = "Find a global fragment function from its enclosing namespace extension."
clauses = ["module.reach", "basic.lookup.unqual"]
units = ["units/module_fragment_unqualified.cppm"]
mode = "run"
result = 42
*/
import module_fragment_unqualified;
int main() { return ns::invoke(); }
