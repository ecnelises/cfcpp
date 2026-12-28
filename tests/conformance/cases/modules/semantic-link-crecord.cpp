/* cf-test
purpose = "Instantiate a class template introduced in a linkage specification."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_crecord.cppm"]
mode = "run"
result = 42
*/
import semantic_link_crecord;
int main() { return item<int>{42}.x; }
