/* cf-test
purpose = "Reject an exported using-declaration naming a module-linkage overload alongside an exported function."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_overload;
namespace detail {
export int item(long);
int item(int);
}                          // namespace detail
export using detail::item; // cf-fail
