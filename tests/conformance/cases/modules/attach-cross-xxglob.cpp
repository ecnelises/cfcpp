/* cf-test
purpose = "Define an imported C++ function in another global-module unit."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_xxglob.cppm"]
mode = "run"
result = 42
*/
import attach_cross_xxglob;
int f(int n) { return 2 * n; }
int main() { return f(21); }
