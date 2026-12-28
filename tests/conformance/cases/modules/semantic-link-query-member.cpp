/* cf-test
purpose = "Inherit linkage for member functions and static data members while excluding non-static fields."
clauses = ["meta.reflection.queries", "basic.link", "module.unit"]
years = [26]
units = ["units/semantic_link_query_member.cppm"]
mode = "run"
result = 42
*/
import semantic_link_query_member;
int main() { return answer(); }
