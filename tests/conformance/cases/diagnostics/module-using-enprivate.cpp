/* cf-test
purpose = "Reject an exported using-declaration naming an individual enumerator of a module-linkage enum."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_enprivate;
namespace detail {
enum class E { item = 42 };
}
export using detail::E::item; // cf-fail
