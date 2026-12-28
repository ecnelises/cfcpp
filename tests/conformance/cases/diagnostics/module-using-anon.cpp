/* cf-test
purpose = "Reject an exported using-declaration naming a function introduced in an anonymous namespace."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_anon;
namespace detail {
namespace {
int item(int a) { return a; }
} // namespace
} // namespace detail
export using detail::item; // cf-fail
