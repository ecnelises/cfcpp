/* cf-test
purpose = "Reintroduce a type alias for a hidden enumeration."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_ealias.cppm"]
mode = "run"
result = 42
*/
import semantic_link_ealias;
int main() { return int(item::answer); }
