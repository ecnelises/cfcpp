/* cf-test
purpose = "Check module and external linkage of namespace and thread-local objects against an internal static object."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_object.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_object;
int main() { return answer(); }
