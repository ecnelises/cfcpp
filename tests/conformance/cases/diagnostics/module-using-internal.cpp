/* cf-test
purpose = "Reject an exported using-declaration naming a static function."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_internal;
namespace detail {
static int item(int a) { return a; }
}                          // namespace detail
export using detail::item; // cf-fail
