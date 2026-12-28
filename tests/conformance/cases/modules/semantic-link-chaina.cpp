/* cf-test
purpose = "Preserve the type alias exception through another namespace."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_chaina.cppm"]
mode = "run"
result = 42
*/
import semantic_link_chaina;
int main() { return item{42}.x; }
