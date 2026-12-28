/* cf-test
purpose = "Use a distinct overload in the global module alongside a named module function."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fnover.cppm"]
mode = "run"
result = 42
*/
import attach_cross_fnover;
int f(long n) { return int(n) + 10; }
int main() { return f(41); }
