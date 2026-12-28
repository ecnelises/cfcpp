/* cf-test
purpose = "Resolve a variable defined in an imported named module."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_data.cppm"]
mode = "run"
result = 42
*/
import named.data;
int main() { return result; }
