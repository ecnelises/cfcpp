/* cf-test
purpose = "Link the visible overload without exposing its module-private sibling."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_ovr.cppm"]
mode = "run"
result = 42
*/
import named.ovr;
int main() { return f(41); }
