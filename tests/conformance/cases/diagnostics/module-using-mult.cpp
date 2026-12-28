/* cf-test
purpose = "Reject an exported using-declaration naming a non-exportable second using-declarator."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_mult;
namespace detail {
export int ok(int);
int item(int);
}                                      // namespace detail
export using detail::ok, detail::item; // cf-fail
