/* cf-test
purpose = "Reject a TU-local type inside a nested dependent default without instantiating the template."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_argument_default;
namespace { struct Hidden {}; }
template <class T> struct Box {};
template <class T, class U> struct Pair {};
export template <class T, class U = Pair<T, Box<Hidden*>>> // cf-fail
struct Visible {};
