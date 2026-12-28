/* cf-test
purpose = "Add a distinct overload of an imported globally attached function."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_globfd.cppm"]
mode = "run"
result = 42
*/
import attach_cross_globfd;
int inc(long n) { return int(n) + 2; }
int main() { return inc(41); }
