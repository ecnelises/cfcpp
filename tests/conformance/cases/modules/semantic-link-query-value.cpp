/* cf-test
purpose = "Distinguish the linkage of a variable template from storage chosen for an instantiation."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_value.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_value;
int main() { return answer(); }
