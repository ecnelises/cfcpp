/* cf-test
purpose = "Use a function template declaration to determine linkage of its specializations."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_call.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_call;
int main() { return answer(); }
