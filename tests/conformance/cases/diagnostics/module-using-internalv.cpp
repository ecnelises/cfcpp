/* cf-test
purpose = "Reject an exported using-declaration naming a static object."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_internalv;
namespace detail {
static int item = 42;
}
export using detail::item; // cf-fail
