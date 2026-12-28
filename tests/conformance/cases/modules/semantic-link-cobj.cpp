/* cf-test
purpose = "Resolve a C object through the exported binding."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_cobj.cppm"]
mode = "run"
result = 42
*/
import semantic_link_cobj;
int main() { return sizeof(item) == sizeof(int) ? 42 : 0; }
