/* cf-test
purpose = "Reject an exported using-declaration naming a hidden function introduced by a using-declaration in an export block."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_reexp;
namespace detail {
int item(int a) { return a; }
} // namespace detail
export {
  using detail::item; // cf-fail
}
