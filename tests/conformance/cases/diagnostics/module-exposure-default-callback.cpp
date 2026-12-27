/* cf-test
purpose = "Check a TU-local function named by a deduced constant template parameter's default."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_default_callback;
namespace detail { static int f() { return 42; } }
export template <auto Call = &detail::f> struct Visible {}; // cf-fail
