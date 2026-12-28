/* cf-test
purpose = "Expose an enumeration declared in a linkage specification."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_ctype.cppm"]
mode = "run"
result = 42
*/
import semantic_link_ctype;
int main() { return int(item::answer); }
