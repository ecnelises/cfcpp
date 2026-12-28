/* cf-test
purpose = "Keep a static member definition within its class in an exported namespace."
clauses = ["module.interface", "class.static.data"]
units = ["units/semantic_export_scope_member.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_member;
int main() { return tools::Config::step; }
