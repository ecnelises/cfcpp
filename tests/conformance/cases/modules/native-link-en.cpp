/* cf-test
purpose = "Pass a scoped enumeration to a function with the same module attachment."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_en.cppm"]
mode = "run"
result = 42
*/
import named.en;
int main() { return echo(Flag::A); }
