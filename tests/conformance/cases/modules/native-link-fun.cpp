/* cf-test
purpose = "Import and call a function in the namespace of a dotted module."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_fun.cppm"]
mode = "run"
result = 42
*/
import named.fun;
int main() { return wire::twice(21); }
