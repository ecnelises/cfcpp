/* cf-test
purpose = "Reject an exported using-declaration naming the enumerators of a module-linkage enum."
clauses = ["module.interface", "basic.link", "enum.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_enexport;
namespace detail {
enum class E { item = 42 };
}
export using enum detail::E; // cf-fail
