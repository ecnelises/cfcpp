/* cf-test
purpose = "Keep global attachment through two using-declarations."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_cchain.cppm"]
mode = "run"
result = 42
*/
import semantic_link_cchain;
int main() { return item(42); }
