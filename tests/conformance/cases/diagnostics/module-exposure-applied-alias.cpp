/* cf-test
purpose = "A dependent exported alias cannot hide a TU-local argument of the named specialization."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_applied_alias;
namespace { struct Hidden {}; }
template <class T, class U> struct Pair {};
export template <class T> using Visible = Pair<Hidden, T>; // cf-fail
