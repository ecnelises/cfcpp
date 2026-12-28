/* cf-test
purpose = "Bind a qualified out-of-line member to its original class in a named module."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_cls.cppm"]
mode = "run"
result = 42
*/
import named.cls;
int main() { return wire::A{42}.get(); }
