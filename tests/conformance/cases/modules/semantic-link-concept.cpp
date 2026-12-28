/* cf-test
purpose = "Use an exported binding for a concept declared in a linkage specification."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_concept.cppm"]
mode = "run"
result = 42
*/
import semantic_link_concept;
int main() { return item<int> ? 42 : 0; }
