/* cf-test
purpose = "Reject an exported using-declaration naming a module-linkage class in its own namespace."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_cyclic;
namespace detail {
struct item {};
} // namespace detail
namespace detail {
export using detail::item; // cf-fail
}
