/* cf-test
purpose = "Match declarations across repeated namespace definitions after import."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fns.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fns;
namespace ns {
int f(int x) { return x; } // cf-fail
} // namespace ns
