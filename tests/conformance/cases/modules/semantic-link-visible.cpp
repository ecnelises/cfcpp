/* cf-test
purpose = "Export an already exported function under another namespace binding."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_visible.cppm"]
mode = "run"
result = 42
*/
import semantic_link_visible;
int main() { return item(42); }
