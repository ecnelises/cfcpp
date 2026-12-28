/* cf-test
purpose = "Reject an exported using-declaration naming an enumeration with module linkage."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_enum;
namespace detail {
enum class item { A };
}
export using detail::item; // cf-fail
