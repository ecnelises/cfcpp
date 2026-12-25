/* cf-test
purpose = "Reject an uninstantiated exported function template in a module interface whose body calls a static TU-local helper"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_template_body;
static int helper() { return 1; }
export template <class T> int f(T x) { return helper() + x; } // cf-fail
