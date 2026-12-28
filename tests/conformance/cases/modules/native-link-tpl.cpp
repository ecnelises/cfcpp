/* cf-test
purpose = "Preserve a class specialization in the signature of an imported function."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_tpl.cppm"]
mode = "run"
result = 42
*/
import named.tpl;
int main() { return sum({42}); }
