/* cf-test
purpose = "Reject a template with an incompatible constant parameter in a consumer."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_invalid.cppm"]
mode = "diagnose"
code = "E.template"
*/
import semantic_bound_invalid;
template<int N> struct Int {};
Apply<int *, Int> bad; // cf-fail
