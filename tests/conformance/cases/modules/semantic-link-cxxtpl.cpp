/* cf-test
purpose = "Use a global-module function template through its exported binding."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_cxxtpl.cppm"]
mode = "run"
result = 42
*/
import semantic_link_cxxtpl;
int main() { return item(42); }
