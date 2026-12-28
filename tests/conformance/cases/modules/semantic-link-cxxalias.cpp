/* cf-test
purpose = "Retain an alias for a class declared within a C++ linkage specification."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_cxxalias.cppm"]
mode = "run"
result = 42
*/
import semantic_link_cxxalias;
int main() { return item{42}.x; }
