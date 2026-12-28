/* cf-test
purpose = "Distinguish template linkage from the absence of linkage for a type alias."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_generic.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_generic;
int main() { return answer(); }
