/* cf-test
purpose = "Reintroduce a class declared in a C++ linkage specification."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_cxxclass.cppm"]
mode = "run"
result = 42
*/
import semantic_link_cxxclass;
int main() { return item{42}.v; }
