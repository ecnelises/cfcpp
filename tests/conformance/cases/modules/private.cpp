/* cf-test
purpose = "An exported function can be defined in the private fragment of its interface"
clauses = ["module.private.frag","module.interface"]
mode = "run"
result = 42
units = ["units/private.cppm"]
*/
import restricted;
int main() { return scale(7); }
