/* cf-test
purpose = "Reject an exported inline variable initializer in a module interface that exposes a static TU-local variable address"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_inline_init;
static int secret = 1;
export inline int *p = &secret; // cf-fail
