/* cf-test
purpose = "Preserve global module attachment of an exported linkage specification."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_glob.cppm"]
mode = "run"
result = 42
*/
import named.glob;
int main() { return add(21); }
