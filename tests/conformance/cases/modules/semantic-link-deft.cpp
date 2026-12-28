/* cf-test
purpose = "Reintroduce an exported class with external linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_deft.cppm"]
mode = "run"
result = 42
*/
import semantic_link_deft;
int main() { return item{42}.v; }
