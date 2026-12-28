/* cf-test
purpose = "Resolve the definition of an exported class static data member."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_mem.cppm"]
mode = "run"
result = 42
*/
import named.mem;
int main() { return A::result; }
