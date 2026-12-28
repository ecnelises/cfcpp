/* cf-test
purpose = "Reject an exported using-declaration naming an extern object attached to the named module."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_objext;
namespace detail {
extern int item;
}
export using detail::item; // cf-fail
