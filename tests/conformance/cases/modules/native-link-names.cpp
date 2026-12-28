/* cf-test
purpose = "Call an imported function in nested namespaces."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_names.cppm"]
mode = "run"
result = 42
*/
import named.names;
int main() { return abc::xyz::answer(41); }
