/* cf-test
purpose = "Reject an exported using-declaration naming an internal overload alongside an exported function."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_intermix;
namespace detail {
export int item(int);
static int item(long);
}                          // namespace detail
export using detail::item; // cf-fail
