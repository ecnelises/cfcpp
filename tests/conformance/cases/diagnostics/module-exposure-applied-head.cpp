/* cf-test
purpose = "Check the nested type arguments of a template template parameter's default."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_applied_head;
namespace { struct Hidden {}; }
template <class T, class U> struct Pair {};
export template <template <class X, class = Pair<Hidden, X>> class C> // cf-fail
struct Visible {};
