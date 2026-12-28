/* cf-test
purpose = "Define an imported C function in the global module."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_cglob.cppm"]
mode = "run"
result = 42
*/
import attach_cross_cglob;
int f(int n) { return 2 * n; }
int main() { return f(21); }
