/* cf-test
purpose = "Combine a global-module function and an exported module function."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_shownmix.cppm"]
mode = "run"
result = 42
*/
import semantic_link_shownmix;
int main() { return item(42); }
