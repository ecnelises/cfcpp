/* cf-test
purpose = "Implementation-only names do not leak from the primary interface"
clauses = ["module.import","module.interface"]
mode = "diagnose"
units = ["units/internal.cppm","units/detail.cppm"]
code = "E.lookup.name"
*/
import detail;
int main() { return helper(7); } // cf-fail
