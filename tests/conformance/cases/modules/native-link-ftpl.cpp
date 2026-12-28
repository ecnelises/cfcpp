/* cf-test
purpose = "Use a function template instantiated in the named interface."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_ftpl.cppm"]
mode = "run"
result = 42
*/
import named.ftpl;
int main() { return add(21); }
