/* cf-test
purpose = "Pass an aggregate to a function attached to the same named module."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_cls2.cppm"]
mode = "run"
result = 42
*/
import named.cls2;
int main() { return probe({42}); }
