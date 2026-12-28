/* cf-test
purpose = "Reject an exported using-declaration naming a variable template with module linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_var;
namespace detail {
template<class T> inline int item = 42;
}
export using detail::item; // cf-fail
