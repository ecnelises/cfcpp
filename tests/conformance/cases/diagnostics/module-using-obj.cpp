/* cf-test
purpose = "Reject an exported using-declaration naming a module-linkage object."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_obj;
namespace detail {
int item = 42;
}
export using detail::item; // cf-fail
