/* cf-test
purpose = "Reintroduce an exported object with external linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_pubobj.cppm"]
mode = "run"
result = 42
*/
import semantic_link_pubobj;
int main() { return item; }
