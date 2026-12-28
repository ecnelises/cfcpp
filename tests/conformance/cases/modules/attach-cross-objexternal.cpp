/* cf-test
purpose = "Define an object after an imported C linkage declaration."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_objexternal.cppm"]
mode = "run"
result = 42
*/
import attach_cross_objexternal;
int x = 42;
int main() { return x; }
