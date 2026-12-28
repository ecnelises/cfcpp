/* cf-test
purpose = "Resolve member template and specialized class member linkage through their declaring class."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_pattern.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_pattern;
int main() { return answer(); }
