/* cf-test
purpose = "Reject an exported using-declaration naming a module-linkage function in its own namespace."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_self;
namespace detail {
int item(int);
}
namespace detail {
export using ::detail::item; // cf-fail
}
