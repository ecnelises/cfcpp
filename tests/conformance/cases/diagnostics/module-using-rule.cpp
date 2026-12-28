/* cf-test
purpose = "Reject an exported using-declaration naming a concept with module linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_rule;
namespace detail {
template<class T>
concept item = sizeof(T) > 0;
}
export using detail::item; // cf-fail
