/* cf-test
purpose = "Compare module functions, exported functions, static functions and linkage specifications."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_function.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_function;
int main() { return answer(); }
