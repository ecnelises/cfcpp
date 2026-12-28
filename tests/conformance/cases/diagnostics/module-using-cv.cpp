/* cf-test
purpose = "Reject an exported using-declaration naming a const variable in the purview of a module interface."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_cv;
namespace detail {
const int item = 42;
}
export using detail::item; // cf-fail
