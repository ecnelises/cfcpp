/* cf-test
purpose = "Alias an imported class in a non-module translation unit."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_alias.cppm"]
mode = "run"
result = 42
*/
import attach_cross_alias;
using B = A;
int main() { return B{42}.v; }
