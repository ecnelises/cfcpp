/* cf-test
purpose = "Reject an exported using-declaration naming a function template with module linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_template;
namespace detail {
template<class T> int item(T a) { return a; }
}                          // namespace detail
export using detail::item; // cf-fail
