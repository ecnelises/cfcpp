/* cf-test
purpose = "Exclude an imported function whose type requirement would form a reference to void."
clauses = ["module.interface", "module.import", "expr.prim.req.type"]
units = ["units/semantic_template_failure.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_template_failure;
int main() { return choose<void>(); } // cf-fail
