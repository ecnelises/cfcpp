/* cf-test
purpose = "Keep an ordinary overload and a global-module function template in one exported set."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_ctplpair.cppm"]
mode = "run"
result = 42
*/
import semantic_link_ctplpair;
int main() { return item(42); }
