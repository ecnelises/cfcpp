/* cf-test
purpose = "Expose a global-module function under its original namespace name."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_shownself.cppm"]
mode = "run"
result = 42
*/
import semantic_link_shownself;
int main() { return detail::item(42); }
