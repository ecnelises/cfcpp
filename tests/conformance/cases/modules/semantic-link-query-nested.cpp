/* cf-test
purpose = "Follow the enclosing class through nested types and nested enumerations."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_nested;
int main() { return answer(); }
