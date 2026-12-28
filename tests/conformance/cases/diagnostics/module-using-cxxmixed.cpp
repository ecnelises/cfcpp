/* cf-test
purpose = "Reject an exported using-declaration naming a module-linkage overload alongside a global-module function."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_cxxmixed;
namespace detail {
extern "C++" int item(int);
int item(long);
}                          // namespace detail
export using detail::item; // cf-fail
