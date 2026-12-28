/* cf-test
purpose = "Introduce a global-module C++ function through an exported binding."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_cxx.cppm"]
mode = "run"
result = 42
*/
import semantic_link_cxx;
int main() { return item(42); }
