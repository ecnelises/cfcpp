/* cf-test
purpose = "Complete an imported object whose declaration has global attachment."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_globobj.cppm"]
mode = "run"
result = 42
*/
import attach_cross_globobj;
int x = 42;
int main() { return x; }
