/* cf-test
purpose = "Distinguish a namespace from its aliases and names introduced in an anonymous namespace."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_scope.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_scope;
int main() { return answer(); }
