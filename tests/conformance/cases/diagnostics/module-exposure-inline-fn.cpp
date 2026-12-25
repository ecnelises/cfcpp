/* cf-test
purpose = "Reject an exported inline function in a module interface whose body exposes a static TU-local helper"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_inline_fn;
static int helper() { return 1; }
export inline int f() { return helper(); } // cf-fail
