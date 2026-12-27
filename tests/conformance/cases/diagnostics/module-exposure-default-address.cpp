/* cf-test
purpose = "Taking a usable internal constant's address in a template default exposes its identity."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_default_address;
static constexpr int key = 42;
export template <const int *P = &(key)> struct Visible {}; // cf-fail
