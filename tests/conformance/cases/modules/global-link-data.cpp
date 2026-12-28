/* cf-test
purpose = "Read a global namespace object defined in a linkage specification in a named module."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_data.cppm"]
mode = "run"
result = 42
*/
extern int answer;
int main() { return answer; }
