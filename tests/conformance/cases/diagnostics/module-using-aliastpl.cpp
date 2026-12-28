/* cf-test
purpose = "Reject an exported using-declaration naming an alias template with module linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_aliastpl;
namespace detail {
template<class T> using item = T;
}
export using detail::item; // cf-fail
