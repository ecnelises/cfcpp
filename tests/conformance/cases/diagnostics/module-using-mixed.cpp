/* cf-test
purpose = "Reject an exported using-declaration naming a hidden function template alongside an exported overload."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_mixed;
namespace detail {
export int item(long);
template<class T> int item(T);
}                          // namespace detail
export using detail::item; // cf-fail
