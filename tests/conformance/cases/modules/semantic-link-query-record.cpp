/* cf-test
purpose = "Check named record and enumeration linkage including C++ linkage specifications."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_record.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_record;
int main() { return answer(); }
