/* cf-test
purpose = "Reject an exported using-declaration naming a module-linkage variable reached through a second namespace."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module reject_link_chaino;
namespace detail {
int item = 42;
}
namespace middle {
using detail::item;
}
export using middle::item; // cf-fail
