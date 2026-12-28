/* cf-test
purpose = "Reject conversion between specializations with different deduced integer types."
clauses = ["module.import", "temp.arg.nontype", "temp.type"]
units = ["units/semantic_auto_negative.cppm"]
mode = "diagnose"
code = "E.type.conversion"
*/
import semantic_auto_negative;
int main() { A x; Tag<40u> y = x; return 1; } // cf-fail
